import React, { useMemo, useState } from 'react';
import {
  ArrowDown,
  ArrowUp,
  ArrowUpDown,
  Check,
  ChevronDown,
  ChevronRight,
  FileCode2,
  Folder,
  FolderOpen,
  FolderTree,
  Info,
  Minus,
  Search,
  Sparkles,
  Trash,
  Trash2,
} from 'lucide-react';
import type { DeleteMode, ModelItem, SortDirection, SortField } from '../types/comfy';
import type { Strings } from '../utils/i18n';
import { formatBytes } from '../utils/scanner';

interface ModelTableProps {
  mode: 'unused' | 'used';
  models: ModelItem[];
  selectedIds: Set<string>;
  onToggleSelect: (id: string) => void;
  onToggleFolderSelect: (ids: string[], select: boolean) => void;
  onSelectAllVisible: (ids: string[]) => void;
  onUnselectAllVisible: (ids: string[]) => void;
  onInspectModel: (model: ModelItem) => void;
  onRequestDelete: (deleteMode: DeleteMode) => void;
  folderFilter: string;
  onFolderFilterChange: (folder: string) => void;
  onRevealFile: (model: ModelItem) => void;
  t: Strings;
}

function compareModels(a: ModelItem, b: ModelItem, field: SortField, dir: SortDirection): number {
  const mult = dir === 'asc' ? 1 : -1;
  switch (field) {
    case 'folder': {
      const cmp = a.folder.localeCompare(b.folder, undefined, { sensitivity: 'base' });
      if (cmp !== 0) return cmp * mult;
      return a.subPath.localeCompare(b.subPath, undefined, { sensitivity: 'base' }) * mult;
    }
    case 'name':
      return a.subPath.localeCompare(b.subPath, undefined, { sensitivity: 'base' }) * mult;
    case 'size':
      return (a.sizeBytes - b.sizeBytes) * mult;
    case 'workflows':
      return (a.usedInWorkflows.length - b.usedInWorkflows.length) * mult;
    case 'format':
      return a.ext.localeCompare(b.ext) * mult;
    default:
      return 0;
  }
}

export const ModelTable: React.FC<ModelTableProps> = ({
  mode,
  models,
  selectedIds,
  onToggleSelect,
  onToggleFolderSelect,
  onSelectAllVisible,
  onUnselectAllVisible,
  onInspectModel,
  onRequestDelete,
  folderFilter,
  onFolderFilterChange,
  onRevealFile,
  t,
}) => {
  const [searchQuery, setSearchQuery] = useState('');
  const [groupByFolder, setGroupByFolder] = useState(true);
  const [hideCacheFiles, setHideCacheFiles] = useState(true);
  const [sortField, setSortField] = useState<SortField>('size');
  const [sortDir, setSortDir] = useState<SortDirection>('desc');
  const [collapsedFolders, setCollapsedFolders] = useState<Set<string>>(new Set());

  const modeModels = useMemo(
    () => models.filter((m) => (mode === 'used' ? m.used : !m.used)),
    [models, mode]
  );

  const availableFolders = useMemo(() => {
    const map = new Map<string, number>();
    for (const m of modeModels) {
      map.set(m.folder, (map.get(m.folder) || 0) + 1);
    }
    return Array.from(map.entries()).sort((a, b) => a[0].localeCompare(b[0]));
  }, [modeModels]);

  const cacheCount = useMemo(
    () => modeModels.filter((m) => m.isCacheOrMeta).length,
    [modeModels]
  );

  const filteredAndSorted = useMemo(() => {
    const q = searchQuery.trim().toLowerCase();
    const list = modeModels.filter((m) => {
      if (folderFilter !== 'all' && m.folder !== folderFilter) return false;
      if (hideCacheFiles && m.isCacheOrMeta) return false;
      if (!q) return true;
      return (
        m.name.toLowerCase().includes(q) ||
        m.relPath.toLowerCase().includes(q) ||
        m.folder.toLowerCase().includes(q) ||
        m.roleLabel.toLowerCase().includes(q) ||
        (m.architectureHint?.toLowerCase().includes(q) ?? false) ||
        m.usedInWorkflows.some((w) => w.toLowerCase().includes(q))
      );
    });

    return [...list].sort((a, b) => compareModels(a, b, sortField, sortDir));
  }, [modeModels, folderFilter, hideCacheFiles, searchQuery, sortField, sortDir]);

  const groupedFolders = useMemo(() => {
    if (!groupByFolder) return [];
    const map = new Map<string, ModelItem[]>();
    for (const m of filteredAndSorted) {
      const arr = map.get(m.folder);
      if (arr) arr.push(m);
      else map.set(m.folder, [m]);
    }

    const groups = Array.from(map.entries()).map(([folder, items]) => ({
      folder,
      items,
      totalBytes: items.reduce((s, x) => s + x.sizeBytes, 0),
    }));

    if (sortField === 'folder') {
      groups.sort((a, b) =>
        sortDir === 'asc' ? a.folder.localeCompare(b.folder) : b.folder.localeCompare(a.folder)
      );
    } else if (sortField === 'size') {
      groups.sort((a, b) =>
        sortDir === 'asc' ? a.totalBytes - b.totalBytes : b.totalBytes - a.totalBytes
      );
    } else {
      groups.sort((a, b) => b.totalBytes - a.totalBytes);
    }

    return groups;
  }, [groupByFolder, filteredAndSorted, sortField, sortDir]);

  const handleSort = (field: SortField) => {
    if (sortField === field) {
      setSortDir((prev) => (prev === 'asc' ? 'desc' : 'asc'));
    } else {
      setSortField(field);
      setSortDir(field === 'size' || field === 'workflows' ? 'desc' : 'asc');
    }
  };

  const renderSortIcon = (field: SortField) => {
    if (sortField !== field) {
      return <ArrowUpDown className="h-3.5 w-3.5 text-[var(--text-muted)] opacity-70" aria-hidden="true" />;
    }
    return sortDir === 'asc' ? (
      <ArrowUp className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
    ) : (
      <ArrowDown className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
    );
  };

  const toggleCollapse = (folder: string) => {
    setCollapsedFolders((prev) => {
      const next = new Set(prev);
      if (next.has(folder)) next.delete(folder);
      else next.add(folder);
      return next;
    });
  };

  const visibleIds = useMemo(() => filteredAndSorted.map((m) => m.id), [filteredAndSorted]);
  const selectedInMode = useMemo(
    () => modeModels.filter((m) => selectedIds.has(m.id)),
    [modeModels, selectedIds]
  );
  const selectedBytesInMode = useMemo(
    () => selectedInMode.reduce((sum, m) => sum + m.sizeBytes, 0),
    [selectedInMode]
  );

  const selectCacheOnly = () => {
    const cacheIds = filteredAndSorted.filter((m) => m.isCacheOrMeta).map((m) => m.id);
    onToggleFolderSelect(cacheIds, true);
  };

  const renderModelRow = (m: ModelItem) => {
    const checked = selectedIds.has(m.id);
    return (
      <tr
        key={m.id}
        onClick={() => onToggleSelect(m.id)}
        className={`group border-b border-[var(--border-subtle)] transition-colors cursor-pointer ${
          checked
            ? 'bg-[var(--bg-selected-row)] hover:bg-[var(--bg-selected-row-hover)]'
            : 'hover:bg-[var(--bg-hover)]'
        }`}
      >
        {/* First column: selection checkbox (both Unused and Used), plus folder name when ungrouped */}
        <td
          className={`${groupByFolder ? 'w-14' : 'w-44'} px-4 py-3 align-middle whitespace-nowrap`}
          onClick={(e) => {
            e.stopPropagation();
            onToggleSelect(m.id);
          }}
        >
          <div className="flex items-center gap-2.5">
            <button
              type="button"
              role="checkbox"
              aria-checked={checked}
              aria-label={t.table.selectModelAria(m.name)}
              onClick={(e) => {
                e.stopPropagation();
                onToggleSelect(m.id);
              }}
              className={`flex h-[18px] w-[18px] shrink-0 items-center justify-center rounded-[5px] border transition-colors cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5] ${
                checked
                  ? 'border-[#5B6EF5] bg-[#5B6EF5] text-white'
                  : 'border-[var(--border-checkbox)] bg-[var(--bg-canvas)] text-transparent hover:border-[#8A98FC]'
              }`}
            >
              <Check className="h-3 w-3 stroke-[2.75]" />
            </button>

            {!groupByFolder && (
              <div className="flex items-center gap-1.5 min-w-0">
                <Folder className="h-3.5 w-3.5 shrink-0 text-[#5B6EF5]" aria-hidden="true" />
                <span className="truncate font-mono text-xs font-medium text-[var(--text-code)]">
                  {m.folder}
                </span>
              </div>
            )}
          </div>
        </td>

        {/* Model Name & clean inline metadata */}
        <td className="max-w-[520px] px-4 py-3 align-middle">
          <div className="flex flex-col gap-0.5 min-w-0">
            <div className="flex items-center gap-2 min-w-0">
              <span className="truncate font-mono text-sm text-[var(--text-primary)]" title={m.relPath}>
                {m.subPath}
              </span>
            </div>
            <div className="flex flex-wrap items-center gap-1.5 text-xs text-[var(--text-muted)]">
              <span>{m.safeTensorsMeta?.title || m.roleLabel}</span>
              {m.architectureHint && (
                <>
                  <span aria-hidden="true">·</span>
                  <span className="text-[var(--text-secondary)]">{m.architectureHint}</span>
                </>
              )}
              {m.precisionHint && (
                <>
                  <span aria-hidden="true">·</span>
                  <span className="font-mono">{m.precisionHint}</span>
                </>
              )}
              {m.isCacheOrMeta && (
                <>
                  <span aria-hidden="true">·</span>
                  <span className="text-[var(--text-secondary)]">{t.table.cacheHint}</span>
                </>
              )}
            </div>
          </div>
        </td>

        {/* Context column: Workflows for Used, Role for Unused */}
        <td className="px-4 py-3 align-middle whitespace-nowrap">
          {mode === 'used' ? (
            <div className="flex items-center gap-2 text-xs text-[var(--text-secondary)]">
              <FileCode2 className="h-3.5 w-3.5 text-[var(--text-accent-soft)]" aria-hidden="true" />
              <span className="tabular-nums text-[var(--text-primary)]">
                {t.table.workflowsCount(m.usedInWorkflows.length)}
              </span>
              {m.usedInWorkflows[0] && (
                <span className="hidden xl:inline max-w-[180px] truncate font-mono text-[var(--text-muted)]">
                  · {m.usedInWorkflows[0].split('/').pop()}
                </span>
              )}
            </div>
          ) : (
            <span className="text-xs text-[var(--text-secondary)]">{m.roleLabel}</span>
          )}
        </td>

        {/* Actions: Details + Show in folder */}
        <td
          className="w-44 px-4 py-3 text-center align-middle whitespace-nowrap"
          onClick={(e) => e.stopPropagation()}
        >
          <div className="inline-flex items-center justify-center gap-1.5">
            <button
              type="button"
              onClick={() => onInspectModel(m)}
              className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-elevated)] px-2.5 text-xs font-semibold text-[var(--text-primary)] transition-colors hover:border-[#5B6EF5] hover:bg-[#5B6EF5] hover:text-white cursor-pointer"
            >
              <Info className="h-3.5 w-3.5" aria-hidden="true" />
              <span>{t.table.detailsBtn}</span>
            </button>
            <button
              type="button"
              onClick={() => onRevealFile(m)}
              title={t.table.revealTitle}
              aria-label={`${t.table.revealBtn}: ${m.name}`}
              className="flex h-8 w-8 items-center justify-center rounded-md border border-[var(--border-subtle)] bg-[var(--bg-elevated)] text-[var(--text-secondary)] transition-colors hover:border-[#5B6EF5]/50 hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)] cursor-pointer"
            >
              <FolderOpen className="h-3.5 w-3.5" />
            </button>
          </div>
        </td>

        {/* Size column */}
        <td className="px-4 py-3 text-right align-middle whitespace-nowrap">
          <span className="font-mono text-sm tabular-nums text-[var(--text-primary)]">
            {formatBytes(m.sizeBytes)}
          </span>
        </td>
      </tr>
    );
  };

  return (
    <div className="flex flex-col gap-4">
      {/* Toolbar */}
      <div className="flex flex-col gap-3 rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)] p-4 lg:flex-row lg:items-center lg:justify-between">
        <div className="flex flex-1 flex-wrap items-center gap-3">
          {/* Search */}
          <div className="relative min-w-[240px] flex-1 max-w-md">
            <Search
              className="pointer-events-none absolute left-3 top-1/2 h-4 w-4 -translate-y-1/2 text-[var(--text-muted)]"
              aria-hidden="true"
            />
            <input
              type="text"
              value={searchQuery}
              onChange={(e) => setSearchQuery(e.target.value)}
              placeholder={t.table.searchPlaceholder}
              className="h-10 w-full rounded-lg border border-[var(--border-strong)] bg-[var(--bg-canvas)] pl-9 pr-3 text-sm text-[var(--text-primary)] placeholder-[var(--text-muted)] focus:border-[#5B6EF5] focus:outline-none"
            />
          </div>

          {/* Folder Filter */}
          <select
            value={folderFilter}
            onChange={(e) => onFolderFilterChange(e.target.value)}
            aria-label={t.table.folderFilterAria}
            className="h-10 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-canvas)] px-3 text-sm text-[var(--text-primary)] focus:border-[#5B6EF5] focus:outline-none cursor-pointer"
          >
            <option value="all">{t.table.allFolders(modeModels.length)}</option>
            {availableFolders.map(([folderName, count]) => (
              <option key={folderName} value={folderName}>
                {folderName} ({count})
              </option>
            ))}
          </select>
        </div>

        <div className="flex flex-wrap items-center gap-2">
          <button
            type="button"
            onClick={() => setGroupByFolder((v) => !v)}
            className={`inline-flex h-10 items-center gap-2 rounded-lg border px-3.5 text-sm font-medium transition-colors whitespace-nowrap shrink-0 cursor-pointer ${
              groupByFolder
                ? 'border-[#5B6EF5] bg-[var(--bg-nav-active)] text-[var(--text-accent-soft)]'
                : 'border-[var(--border-subtle)] bg-[var(--bg-canvas)] text-[var(--text-secondary)] hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)]'
            }`}
          >
            <FolderTree className="h-4 w-4" aria-hidden="true" />
            <span>{t.table.groupByFolder(groupByFolder)}</span>
          </button>

          {cacheCount > 0 && (
            <button
              type="button"
              onClick={() => setHideCacheFiles((v) => !v)}
              className={`inline-flex h-10 items-center gap-2 rounded-lg border px-3.5 text-sm font-medium transition-colors whitespace-nowrap shrink-0 cursor-pointer ${
                hideCacheFiles
                  ? 'border-[#5B6EF5] bg-[var(--bg-nav-active)] text-[var(--text-accent-soft)]'
                  : 'border-[var(--border-subtle)] bg-[var(--bg-canvas)] text-[var(--text-secondary)] hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)]'
              }`}
            >
              <Sparkles className="h-4 w-4" aria-hidden="true" />
              <span>{t.table.cacheToggle(hideCacheFiles, cacheCount)}</span>
            </button>
          )}
        </div>
      </div>

      {/* Table */}
      <div className="overflow-hidden rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)]">
        <div className="overflow-x-auto">
          <table className="w-full border-collapse text-left">
            <thead>
              <tr className="border-b border-[var(--border-subtle)] bg-[var(--bg-elevated)] text-xs font-semibold text-[var(--text-secondary)]">
                <th className={`${groupByFolder ? 'w-14' : 'w-44'} px-4 py-3 whitespace-nowrap`}>
                  <div className="flex items-center gap-2.5">
                    <button
                      type="button"
                      onClick={() => {
                        const allChecked =
                          visibleIds.length > 0 && visibleIds.every((id) => selectedIds.has(id));
                        if (allChecked) onUnselectAllVisible(visibleIds);
                        else onSelectAllVisible(visibleIds);
                      }}
                      title={t.table.selectAllTitle}
                      aria-label={t.table.selectAllTitle}
                      className={`flex h-[18px] w-[18px] shrink-0 items-center justify-center rounded-[5px] border transition-colors cursor-pointer ${
                        visibleIds.length > 0 && visibleIds.every((id) => selectedIds.has(id))
                          ? 'border-[#5B6EF5] bg-[#5B6EF5] text-white'
                          : 'border-[var(--border-checkbox)] bg-[var(--bg-canvas)] text-transparent hover:border-[#8A98FC]'
                      }`}
                    >
                      <Check className="h-3 w-3 stroke-[2.75]" />
                    </button>

                    {!groupByFolder && (
                      <button
                        type="button"
                        onClick={() => handleSort('folder')}
                        className="inline-flex items-center gap-1.5 hover:text-[var(--text-primary)] cursor-pointer"
                      >
                        <span>{t.table.colFolder}</span>
                        {renderSortIcon('folder')}
                      </button>
                    )}
                  </div>
                </th>

                <th className="px-4 py-3 whitespace-nowrap">
                  <button
                    type="button"
                    onClick={() => handleSort('name')}
                    className="inline-flex items-center gap-1.5 hover:text-[var(--text-primary)] cursor-pointer"
                  >
                    <span>{t.table.colModel}</span>
                    {renderSortIcon('name')}
                  </button>
                </th>

                <th className="px-4 py-3 whitespace-nowrap">
                  <button
                    type="button"
                    onClick={() => handleSort(mode === 'used' ? 'workflows' : 'format')}
                    className="inline-flex items-center gap-1.5 hover:text-[var(--text-primary)] cursor-pointer"
                  >
                    <span>{mode === 'used' ? t.table.colWorkflows : t.table.colType}</span>
                    {renderSortIcon(mode === 'used' ? 'workflows' : 'format')}
                  </button>
                </th>

                <th className="w-44 px-4 py-3 text-center whitespace-nowrap">
                  {t.table.colDetails}
                </th>

                <th className="px-4 py-3 text-right whitespace-nowrap">
                  <button
                    type="button"
                    onClick={() => handleSort('size')}
                    className="inline-flex items-center justify-end gap-1.5 hover:text-[var(--text-primary)] cursor-pointer"
                  >
                    <span>{t.table.colSize}</span>
                    {renderSortIcon('size')}
                  </button>
                </th>
              </tr>
            </thead>

            <tbody>
              {filteredAndSorted.length === 0 ? (
                <tr>
                  <td colSpan={5} className="px-6 py-12 text-center text-sm text-[var(--text-secondary)]">
                    {modeModels.length === 0
                      ? mode === 'unused'
                        ? t.table.emptyUnusedAllUsed
                        : t.table.emptyUsedNone
                      : t.table.emptyFiltered}
                  </td>
                </tr>
              ) : groupByFolder ? (
                groupedFolders.map((group, groupIdx) => {
                  const isCollapsed = collapsedFolders.has(group.folder);
                  const folderIds = group.items.map((x) => x.id);
                  const selectedInFolder = folderIds.filter((id) => selectedIds.has(id)).length;
                  const allFolderSelected =
                    folderIds.length > 0 && selectedInFolder === folderIds.length;
                  const someFolderSelected =
                    selectedInFolder > 0 && selectedInFolder < folderIds.length;

                  return (
                    <React.Fragment key={group.folder}>
                      {groupIdx > 0 && (
                        <tr aria-hidden="true" className="h-3 bg-[var(--bg-canvas)]">
                          <td colSpan={5} />
                        </tr>
                      )}
                      {/* Highlighted Folder Group Row */}
                      <tr className="border-y border-[var(--border-subtle)] bg-[var(--bg-group)]">
                        <td colSpan={5} className="px-4 py-2.5">
                          <div className="flex flex-wrap items-center justify-between gap-3">
                            <div className="flex items-center gap-3">
                              <button
                                type="button"
                                role="checkbox"
                                aria-checked={
                                  allFolderSelected
                                    ? true
                                    : someFolderSelected
                                    ? 'mixed'
                                    : false
                                }
                                aria-label={t.table.selectFolderAria(group.folder)}
                                onClick={() =>
                                  onToggleFolderSelect(folderIds, !allFolderSelected)
                                }
                                className={`flex h-[18px] w-[18px] shrink-0 items-center justify-center rounded-[5px] border transition-colors cursor-pointer ${
                                  allFolderSelected || someFolderSelected
                                    ? 'border-[#5B6EF5] bg-[#5B6EF5] text-white'
                                    : 'border-[var(--border-checkbox)] bg-[var(--bg-canvas)] text-transparent hover:border-[#8A98FC]'
                                }`}
                              >
                                {allFolderSelected ? (
                                  <Check className="h-3 w-3 stroke-[2.75]" />
                                ) : someFolderSelected ? (
                                  <Minus className="h-3 w-3 stroke-[2.75]" />
                                ) : null}
                              </button>

                              <button
                                type="button"
                                onClick={() => toggleCollapse(group.folder)}
                                className="inline-flex items-center gap-2.5 text-left cursor-pointer group"
                              >
                                {isCollapsed ? (
                                  <ChevronRight className="h-4 w-4 text-[var(--text-secondary)] group-hover:text-[var(--text-primary)]" />
                                ) : (
                                  <ChevronDown className="h-4 w-4 text-[var(--text-secondary)] group-hover:text-[var(--text-primary)]" />
                                )}
                                <Folder className="h-4 w-4 text-[#5B6EF5]" aria-hidden="true" />
                                <span className="font-mono text-sm font-semibold text-[var(--text-primary)]">
                                  {group.folder}
                                </span>
                                <span className="text-xs text-[var(--text-secondary)] tabular-nums">
                                  ({group.items.length})
                                </span>
                                {selectedInFolder > 0 && (
                                  <span className="text-xs text-[var(--text-accent-soft)] tabular-nums">
                                    {t.table.selectedCountInFolder(selectedInFolder)}
                                  </span>
                                )}
                              </button>
                            </div>

                            <span className="font-mono text-xs font-semibold tabular-nums text-[var(--text-accent-soft)]">
                              {formatBytes(group.totalBytes)}
                            </span>
                          </div>
                        </td>
                      </tr>

                      {!isCollapsed && group.items.map((item) => renderModelRow(item))}
                    </React.Fragment>
                  );
                })
              ) : (
                filteredAndSorted.map((item) => renderModelRow(item))
              )}
            </tbody>
          </table>
        </div>
      </div>

      {/* Bottom Cleanup Action Bar (both Unused and Used tabs) */}
      {modeModels.length > 0 && (
        <div className="sticky bottom-3 z-20 flex flex-col gap-3 rounded-xl border border-[var(--border-strong)] bg-[var(--bg-sticky)] p-4 shadow-2xl backdrop-blur-md lg:flex-row lg:items-center lg:justify-between">
          <div className="flex flex-wrap items-center gap-2">
            <button
              type="button"
              onClick={() => onSelectAllVisible(visibleIds)}
              className="inline-flex h-9 items-center rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3.5 text-xs font-medium text-[var(--text-primary)] transition-colors hover:bg-[var(--bg-btn-secondary-hover)] whitespace-nowrap cursor-pointer"
            >
              {t.table.selectAll(visibleIds.length)}
            </button>
            <button
              type="button"
              onClick={() => onUnselectAllVisible(visibleIds)}
              className="inline-flex h-9 items-center rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3.5 text-xs font-medium text-[var(--text-primary)] transition-colors hover:bg-[var(--bg-btn-secondary-hover)] whitespace-nowrap cursor-pointer"
            >
              {t.table.unselectAll}
            </button>
            {cacheCount > 0 && !hideCacheFiles && (
              <button
                type="button"
                onClick={selectCacheOnly}
                className="inline-flex h-9 items-center rounded-lg border border-[#5B6EF5]/40 bg-[var(--bg-nav-active)] px-3.5 text-xs font-medium text-[var(--text-accent-soft)] transition-colors hover:opacity-90 whitespace-nowrap cursor-pointer"
              >
                {t.table.selectCache(cacheCount)}
              </button>
            )}
          </div>

          <div className="flex flex-wrap items-center justify-between gap-3 lg:justify-end">
            <div className="text-sm text-[var(--text-secondary)] tabular-nums mr-1">
              {t.table.selectedSummary}{' '}
              <span className="font-semibold text-[var(--text-primary)]">
                {selectedInMode.length}
              </span>
              <span className="mx-2 text-[var(--text-muted)]">·</span>
              <span className="font-mono font-semibold text-[var(--text-accent-soft)]">
                {formatBytes(selectedBytesInMode)}
              </span>
            </div>

            <button
              type="button"
              disabled={selectedInMode.length === 0}
              onClick={() => onRequestDelete('trash')}
              className="inline-flex h-10 items-center gap-2 rounded-lg bg-[#5B6EF5] px-4 text-sm font-semibold text-white transition-colors hover:bg-[#7082FA] disabled:cursor-not-allowed disabled:bg-[var(--bg-elevated)] disabled:text-[var(--text-muted)] whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Trash className="h-4 w-4" aria-hidden="true" />
              <span>{t.table.moveToTrash}</span>
            </button>

            <button
              type="button"
              disabled={selectedInMode.length === 0}
              onClick={() => onRequestDelete('permanent')}
              className="inline-flex h-10 items-center gap-2 rounded-lg border border-[#A83842] bg-[var(--bg-danger-subtle)] px-4 text-sm font-semibold text-[var(--text-danger-soft)] transition-colors hover:border-[#EF4444] hover:bg-[#B92A36] hover:text-white disabled:cursor-not-allowed disabled:border-[var(--border-subtle)] disabled:bg-[var(--bg-elevated)] disabled:text-[var(--text-muted)] whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Trash2 className="h-4 w-4" aria-hidden="true" />
              <span>{t.table.deletePermanent}</span>
            </button>
          </div>
        </div>
      )}
    </div>
  );
};
