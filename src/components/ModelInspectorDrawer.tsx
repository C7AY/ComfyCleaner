import React, { useEffect, useState } from 'react';
import {
  BookmarkCheck,
  CheckCircle2,
  Download,
  ExternalLink,
  FileCode2,
  Folder,
  FolderOpen,
  Globe,
  HardDrive,
  Heart,
  Layers,
  Loader2,
  Search,
  Trash2,
  X,
} from 'lucide-react';
import type { CustomModelNote, ModelItem, ModelRemoteInfo } from '../types/comfy';
import type { Strings } from '../utils/i18n';
import { formatBytes, formatNumber } from '../utils/scanner';

interface ModelInspectorDrawerProps {
  model: ModelItem | null;
  totalWorkflows: number;
  customNote?: CustomModelNote;
  onSaveCustomNote: (modelId: string, note: CustomModelNote) => void;
  onClose: () => void;
  onRevealFile: (model: ModelItem) => void;
  t: Strings;
}

export const ModelInspectorDrawer: React.FC<ModelInspectorDrawerProps> = ({
  model,
  totalWorkflows,
  customNote,
  onSaveCustomNote,
  onClose,
  onRevealFile,
  t,
}) => {
  const [remoteInfo, setRemoteInfo] = useState<ModelRemoteInfo | null>(null);
  const [loadingRemote, setLoadingRemote] = useState(false);
  const [remoteError, setRemoteError] = useState<string | null>(null);
  const [customSearchTerm, setCustomSearchTerm] = useState('');

  const [hfUrlInput, setHfUrlInput] = useState('');
  const [mirrorUrlInput, setMirrorUrlInput] = useState('');
  const [noteInput, setNoteInput] = useState('');
  const [savedNotice, setSavedNotice] = useState(false);

  const fetchInfo = async (name: string, relPath: string) => {
    setLoadingRemote(true);
    setRemoteError(null);
    try {
      const params = new URLSearchParams({ name, relPath });
      const res = await fetch(`/api/model-info?${params.toString()}`);
      if (!res.ok) throw new Error('Network request failed');
      const data = (await res.json()) as ModelRemoteInfo;
      setRemoteInfo(data);
      setCustomSearchTerm(data.queryUsed);
    } catch (err) {
      setRemoteError(err instanceof Error ? err.message : 'Request error');
    } finally {
      setLoadingRemote(false);
    }
  };

  useEffect(() => {
    if (!model) {
      setRemoteInfo(null);
      return;
    }
    setHfUrlInput(customNote?.customHfUrl || '');
    setMirrorUrlInput(customNote?.customMirrorUrl || '');
    setNoteInput(customNote?.note || '');
    setSavedNotice(false);
    void fetchInfo(model.name, model.relPath);
  }, [model?.id]);

  if (!model) return null;

  const handleManualSearch = (e: React.FormEvent) => {
    e.preventDefault();
    if (!customSearchTerm.trim()) return;
    void fetchInfo(customSearchTerm.trim(), customSearchTerm.trim());
  };

  const handleSaveCustom = (e: React.FormEvent) => {
    e.preventDefault();
    onSaveCustomNote(model.id, {
      customHfUrl: hfUrlInput.trim() || undefined,
      customMirrorUrl: mirrorUrlInput.trim() || undefined,
      note: noteInput.trim() || undefined,
    });
    setSavedNotice(true);
    setTimeout(() => setSavedNotice(false), 2000);
  };

  const matchReasonText =
    model.matchReason === 'relPath'
      ? t.drawer.reasonRelPath
      : model.matchReason === 'repoFolder'
      ? t.drawer.reasonRepoFolder
      : t.drawer.reasonFilename;

  return (
    <div
      className="fixed inset-0 z-40 flex justify-end bg-black/60 backdrop-blur-[2px]"
      onClick={onClose}
      role="dialog"
      aria-modal="true"
      aria-label={t.drawer.ariaLabel(model.name)}
    >
      <aside
        className="flex h-full w-full max-w-xl flex-col border-l border-[var(--border-strong)] bg-[var(--bg-surface)] shadow-2xl"
        onClick={(e) => e.stopPropagation()}
      >
        {/* Header */}
        <div className="flex items-start justify-between gap-4 border-b border-[var(--border-subtle)] px-6 py-5">
          <div className="min-w-0 flex-1">
            <div className="flex items-center gap-2 text-xs text-[var(--text-secondary)]">
              <Folder className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
              <span className="font-mono">{model.folder}</span>
              <span aria-hidden="true">·</span>
              <span>{model.roleLabel}</span>
            </div>
            <h2 className="mt-1.5 break-all font-display text-lg font-bold text-[var(--text-primary)]">
              {model.name}
            </h2>
          </div>

          <button
            type="button"
            onClick={onClose}
            aria-label={t.drawer.closeAria}
            className="flex h-9 w-9 shrink-0 items-center justify-center rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] text-[var(--text-secondary)] transition-colors hover:text-[var(--text-primary)] cursor-pointer"
          >
            <X className="h-4 w-4" />
          </button>
        </div>

        {/* Scrollable Content */}
        <div className="flex-1 space-y-6 overflow-y-auto px-6 py-5">
          {/* Status & Size grid */}
          <div className="grid grid-cols-2 gap-3">
            <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5">
              <div className="flex items-center gap-2 text-xs text-[var(--text-secondary)]">
                <HardDrive className="h-3.5 w-3.5 text-[var(--text-muted)]" aria-hidden="true" />
                <span>{t.drawer.fileSize}</span>
              </div>
              <div className="mt-1.5 font-mono text-base font-semibold tabular-nums text-[var(--text-primary)]">
                {formatBytes(model.sizeBytes)}
              </div>
              <div className="mt-0.5 font-mono text-[11px] tabular-nums text-[var(--text-muted)]">
                {formatNumber(model.sizeBytes)} {t.drawer.bytesUnit} · {model.ext}
              </div>
            </div>

            <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5">
              <div className="flex items-center gap-2 text-xs text-[var(--text-secondary)]">
                {model.used ? (
                  <CheckCircle2 className="h-3.5 w-3.5 text-[#22C55E]" aria-hidden="true" />
                ) : (
                  <Trash2 className="h-3.5 w-3.5 text-[#EF4444]" aria-hidden="true" />
                )}
                <span>{t.drawer.comfyStatus}</span>
              </div>
              <div className="mt-1.5 text-base font-semibold text-[var(--text-primary)]">
                {model.used ? t.drawer.statusUsed : t.drawer.statusUnused}
              </div>
              <div className="mt-0.5 text-[11px] text-[var(--text-muted)]">
                {model.used
                  ? t.drawer.usedInCount(model.usedInWorkflows.length)
                  : t.drawer.notFoundInCount(totalWorkflows)}
              </div>
            </div>
          </div>

          {/* Relative Path + Show in folder button */}
          <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5">
            <div className="flex items-center justify-between gap-2">
              <span className="text-xs font-medium text-[var(--text-secondary)]">
                {t.drawer.pathInModels}
              </span>
              <button
                type="button"
                onClick={() => onRevealFile(model)}
                className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-surface)] px-2.5 text-xs font-medium text-[var(--text-accent-soft)] transition-colors hover:border-[#5B6EF5] hover:bg-[#5B6EF5] hover:text-white cursor-pointer"
              >
                <FolderOpen className="h-3.5 w-3.5" />
                <span>{t.drawer.revealInFolder}</span>
              </button>
            </div>
            <p className="mt-2 break-all font-mono text-xs text-[var(--text-code)]">
              models/{model.relPath}
            </p>
          </div>

          {/* Architecture & SafeTensors Metadata */}
          {(model.architectureHint || model.precisionHint || model.safeTensorsMeta) && (
            <div className="space-y-2.5">
              <h3 className="flex items-center gap-2 text-xs font-semibold text-[var(--text-secondary)]">
                <Layers className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
                <span>{t.drawer.techHeader}</span>
              </h3>
              <div className="divide-y divide-[var(--border-subtle)] rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] text-xs">
                {model.safeTensorsMeta?.title && (
                  <div className="flex justify-between gap-4 px-3.5 py-2.5">
                    <span className="text-[var(--text-secondary)]">{t.drawer.metaTitle}</span>
                    <span className="text-right font-medium text-[var(--text-primary)]">
                      {model.safeTensorsMeta.title}
                    </span>
                  </div>
                )}
                {(model.safeTensorsMeta?.architecture || model.architectureHint) && (
                  <div className="flex justify-between gap-4 px-3.5 py-2.5">
                    <span className="text-[var(--text-secondary)]">{t.drawer.metaArch}</span>
                    <span className="text-right font-mono text-[var(--text-primary)]">
                      {model.safeTensorsMeta?.architecture || model.architectureHint}
                    </span>
                  </div>
                )}
                {model.safeTensorsMeta?.baseModel && (
                  <div className="flex justify-between gap-4 px-3.5 py-2.5">
                    <span className="text-[var(--text-secondary)]">{t.drawer.metaBase}</span>
                    <span className="text-right font-mono text-[var(--text-primary)]">
                      {model.safeTensorsMeta.baseModel}
                    </span>
                  </div>
                )}
                {model.precisionHint && (
                  <div className="flex justify-between gap-4 px-3.5 py-2.5">
                    <span className="text-[var(--text-secondary)]">{t.drawer.metaPrecision}</span>
                    <span className="text-right font-mono text-[var(--text-primary)]">
                      {model.precisionHint}
                    </span>
                  </div>
                )}
                {typeof model.safeTensorsMeta?.tensorCount === 'number' && (
                  <div className="flex justify-between gap-4 px-3.5 py-2.5">
                    <span className="text-[var(--text-secondary)]">{t.drawer.metaTensors}</span>
                    <span className="text-right font-mono tabular-nums text-[var(--text-primary)]">
                      {formatNumber(model.safeTensorsMeta.tensorCount)}
                    </span>
                  </div>
                )}
                {model.safeTensorsMeta?.description && (
                  <div className="px-3.5 py-2.5 text-[var(--text-secondary)]">
                    {model.safeTensorsMeta.description}
                  </div>
                )}
              </div>
            </div>
          )}

          {/* Workflows Using This Model */}
          <div className="space-y-2.5">
            <h3 className="flex items-center gap-2 text-xs font-semibold text-[var(--text-secondary)]">
              <FileCode2 className="h-3.5 w-3.5 text-[#22C55E]" aria-hidden="true" />
              <span>{t.drawer.workflowsHeader}</span>
            </h3>
            {model.used ? (
              <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5">
                <p className="mb-2 text-xs text-[var(--text-secondary)]">
                  {t.drawer.matchReasonLabel}{' '}
                  <span className="text-[var(--text-primary)]">{matchReasonText}</span>
                </p>
                <ul className="space-y-1.5">
                  {model.usedInWorkflows.map((wf) => (
                    <li
                      key={wf}
                      className="break-all rounded bg-[var(--bg-canvas)] px-2.5 py-1.5 font-mono text-xs text-[var(--text-code)]"
                    >
                      {wf}
                    </li>
                  ))}
                </ul>
              </div>
            ) : (
              <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] px-3.5 py-3 text-xs text-[var(--text-secondary)]">
                {t.drawer.noWorkflowsText(totalWorkflows)}
              </div>
            )}
          </div>

          {/* Live Hugging Face & Mirror Links */}
          <div className="space-y-3">
            <div className="flex items-center justify-between">
              <h3 className="flex items-center gap-2 text-xs font-semibold text-[var(--text-secondary)]">
                <Globe className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
                <span>{t.drawer.searchHeader}</span>
              </h3>
            </div>

            <form onSubmit={handleManualSearch} className="flex gap-2">
              <div className="relative flex-1">
                <Search className="pointer-events-none absolute left-3 top-1/2 h-3.5 w-3.5 -translate-y-1/2 text-[var(--text-muted)]" />
                <input
                  type="text"
                  value={customSearchTerm}
                  onChange={(e) => setCustomSearchTerm(e.target.value)}
                  placeholder={t.drawer.searchPlaceholder}
                  className="h-9 w-full rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-canvas)] pl-8 pr-3 text-xs text-[var(--text-primary)] focus:border-[#5B6EF5] focus:outline-none"
                />
              </div>
              <button
                type="submit"
                disabled={loadingRemote}
                className="h-9 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
              >
                {t.drawer.searchBtn}
              </button>
            </form>

            {loadingRemote ? (
              <div className="flex items-center gap-2 rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-4 text-xs text-[var(--text-secondary)]">
                <Loader2 className="h-4 w-4 animate-spin text-[#5B6EF5]" />
                <span>{t.drawer.searchingText}</span>
              </div>
            ) : remoteError ? (
              <div className="rounded-lg border border-[#EF4444]/30 bg-[#EF4444]/10 p-3 text-xs text-[var(--text-danger-soft)]">
                {remoteError}
              </div>
            ) : remoteInfo ? (
              <div className="space-y-3">
                {remoteInfo.huggingface.length > 0 ? (
                  <div className="space-y-2">
                    {remoteInfo.huggingface.slice(0, 3).map((hf) => (
                      <div
                        key={hf.id}
                        className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5"
                      >
                        <div className="flex items-start justify-between gap-2">
                          <div className="min-w-0">
                            <div className="truncate font-mono text-xs font-semibold text-[var(--text-primary)]">
                              {hf.id}
                            </div>
                            <div className="mt-1 flex flex-wrap items-center gap-2 text-[11px] text-[var(--text-secondary)] tabular-nums">
                              {hf.pipelineTag && <span>{hf.pipelineTag}</span>}
                              {hf.pipelineTag && <span aria-hidden="true">·</span>}
                              <span className="inline-flex items-center gap-1">
                                <Download className="h-3 w-3" />
                                {formatNumber(hf.downloads)}
                              </span>
                              <span aria-hidden="true">·</span>
                              <span className="inline-flex items-center gap-1">
                                <Heart className="h-3 w-3" />
                                {formatNumber(hf.likes)}
                              </span>
                            </div>
                          </div>
                        </div>

                        <div className="mt-3 flex flex-wrap gap-2">
                          <a
                            href={hf.url}
                            target="_blank"
                            rel="noreferrer noopener"
                            className="inline-flex h-8 items-center gap-1.5 rounded-md bg-[#5B6EF5]/15 px-2.5 text-xs font-medium text-[var(--text-accent-soft)] transition-colors hover:bg-[#5B6EF5] hover:text-white"
                          >
                            <span>Hugging Face</span>
                            <ExternalLink className="h-3 w-3" />
                          </a>
                          <a
                            href={hf.mirrorUrl}
                            target="_blank"
                            rel="noreferrer noopener"
                            className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-canvas)] px-2.5 text-xs font-medium text-[var(--text-code)] transition-colors hover:bg-[var(--bg-hover)]"
                          >
                            <span>{t.drawer.mirrorLabel}</span>
                            <ExternalLink className="h-3 w-3" />
                          </a>
                        </div>
                      </div>
                    ))}
                  </div>
                ) : (
                  <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-3.5 text-xs text-[var(--text-secondary)]">
                    {t.drawer.noExactRepo(remoteInfo.queryUsed)}
                  </div>
                )}

                {remoteInfo.civitai.length > 0 && (
                  <div className="space-y-2">
                    <div className="text-[11px] font-medium text-[var(--text-secondary)]">
                      {t.drawer.civitMatches}
                    </div>
                    {remoteInfo.civitai.slice(0, 2).map((civ) => (
                      <div
                        key={civ.id}
                        className="flex items-center justify-between gap-3 rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] px-3.5 py-2.5"
                      >
                        <div className="min-w-0">
                          <div className="truncate text-xs font-medium text-[var(--text-primary)]">
                            {civ.name}
                          </div>
                          <div className="text-[11px] text-[var(--text-muted)]">
                            {civ.type}
                            {civ.baseModel ? ` · ${civ.baseModel}` : ''}
                            {civ.creator ? ` · ${civ.creator}` : ''}
                          </div>
                        </div>
                        <a
                          href={civ.url}
                          target="_blank"
                          rel="noreferrer noopener"
                          className="inline-flex h-8 shrink-0 items-center gap-1 rounded-md border border-[var(--border-strong)] bg-[var(--bg-canvas)] px-2.5 text-xs text-[var(--text-code)] hover:bg-[var(--bg-hover)]"
                        >
                          <span>CivitAI</span>
                          <ExternalLink className="h-3 w-3" />
                        </a>
                      </div>
                    ))}
                  </div>
                )}

                {/* Direct Search Fallback Links */}
                <div className="flex flex-wrap gap-2 pt-1">
                  <a
                    href={remoteInfo.directSearchLinks.huggingfaceSearch}
                    target="_blank"
                    rel="noreferrer noopener"
                    className="inline-flex items-center gap-1 text-xs text-[var(--text-secondary)] hover:text-[var(--text-primary)] underline underline-offset-4"
                  >
                    <span>{t.drawer.searchHf}</span>
                    <ExternalLink className="h-3 w-3" />
                  </a>
                  <span className="text-[var(--text-muted)]">·</span>
                  <a
                    href={remoteInfo.directSearchLinks.hfMirrorSearch}
                    target="_blank"
                    rel="noreferrer noopener"
                    className="inline-flex items-center gap-1 text-xs text-[var(--text-secondary)] hover:text-[var(--text-primary)] underline underline-offset-4"
                  >
                    <span>{t.drawer.searchMirror}</span>
                    <ExternalLink className="h-3 w-3" />
                  </a>
                  <span className="text-[var(--text-muted)]">·</span>
                  <a
                    href={remoteInfo.directSearchLinks.civitaiSearch}
                    target="_blank"
                    rel="noreferrer noopener"
                    className="inline-flex items-center gap-1 text-xs text-[var(--text-secondary)] hover:text-[var(--text-primary)] underline underline-offset-4"
                  >
                    <span>{t.drawer.searchCivit}</span>
                    <ExternalLink className="h-3 w-3" />
                  </a>
                </div>
              </div>
            ) : null}
          </div>

          {/* User Custom Links & Notes */}
          <form
            onSubmit={handleSaveCustom}
            className="space-y-3 rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-elevated)] p-4"
          >
            <div className="flex items-center justify-between">
              <h3 className="flex items-center gap-2 text-xs font-semibold text-[var(--text-primary)]">
                <BookmarkCheck className="h-3.5 w-3.5 text-[#5B6EF5]" aria-hidden="true" />
                <span>{t.drawer.customFormTitle}</span>
              </h3>
              {savedNotice && (
                <span className="text-xs text-[var(--text-success-soft)]">
                  {t.drawer.savedBadge}
                </span>
              )}
            </div>

            <div className="space-y-2">
              <input
                type="url"
                value={hfUrlInput}
                onChange={(e) => setHfUrlInput(e.target.value)}
                placeholder={t.drawer.customHfPlaceholder}
                className="h-9 w-full rounded-md border border-[var(--border-subtle)] bg-[var(--bg-canvas)] px-3 text-xs text-[var(--text-primary)] placeholder-[var(--text-muted)] focus:border-[#5B6EF5] focus:outline-none"
              />
              <input
                type="url"
                value={mirrorUrlInput}
                onChange={(e) => setMirrorUrlInput(e.target.value)}
                placeholder={t.drawer.customMirrorPlaceholder}
                className="h-9 w-full rounded-md border border-[var(--border-subtle)] bg-[var(--bg-canvas)] px-3 text-xs text-[var(--text-primary)] placeholder-[var(--text-muted)] focus:border-[#5B6EF5] focus:outline-none"
              />
              <textarea
                rows={2}
                value={noteInput}
                onChange={(e) => setNoteInput(e.target.value)}
                placeholder={t.drawer.customNotePlaceholder}
                className="w-full rounded-md border border-[var(--border-subtle)] bg-[var(--bg-canvas)] px-3 py-2 text-xs text-[var(--text-primary)] placeholder-[var(--text-muted)] focus:border-[#5B6EF5] focus:outline-none"
              />
            </div>

            <div className="flex flex-wrap items-center justify-between gap-2">
              <div className="flex gap-2">
                {customNote?.customHfUrl && (
                  <a
                    href={customNote.customHfUrl}
                    target="_blank"
                    rel="noreferrer noopener"
                    className="inline-flex items-center gap-1 text-xs text-[var(--text-accent-soft)] hover:underline"
                  >
                    <span>{t.drawer.openLink}</span>
                    <ExternalLink className="h-3 w-3" />
                  </a>
                )}
                {customNote?.customMirrorUrl && (
                  <a
                    href={customNote.customMirrorUrl}
                    target="_blank"
                    rel="noreferrer noopener"
                    className="inline-flex items-center gap-1 text-xs text-[var(--text-secondary)] hover:text-[var(--text-primary)] hover:underline"
                  >
                    <span>{t.drawer.openMirror}</span>
                    <ExternalLink className="h-3 w-3" />
                  </a>
                )}
              </div>
              <button
                type="submit"
                className="h-8 rounded-md bg-[#5B6EF5] px-3 text-xs font-medium text-white hover:bg-[#6E7FF8] cursor-pointer"
              >
                {t.drawer.saveBtn}
              </button>
            </div>
          </form>
        </div>
      </aside>
    </div>
  );
};
