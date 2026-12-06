import React from 'react';
import { ArrowRight, Folder } from 'lucide-react';
import type { FolderSummary } from '../types/comfy';
import type { Strings } from '../utils/i18n';
import { formatBytes } from '../utils/scanner';

interface FolderBreakdownProps {
  folders: FolderSummary[];
  onOpenFolderInTab: (folder: string, tab: 'unused' | 'used') => void;
  t: Strings;
}

export const FolderBreakdown: React.FC<FolderBreakdownProps> = ({
  folders,
  onOpenFolderInTab,
  t,
}) => {
  if (folders.length === 0) {
    return (
      <div className="rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)] p-10 text-center text-sm text-[var(--text-secondary)]">
        {t.folders.empty}
      </div>
    );
  }

  const maxBytes = Math.max(...folders.map((f) => f.totalBytes), 1);

  return (
    <div className="overflow-hidden rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)]">
      <div className="border-b border-[var(--border-subtle)] bg-[var(--bg-elevated)] px-5 py-3.5">
        <h2 className="font-display text-sm font-semibold text-[var(--text-primary)]">
          {t.folders.title}
        </h2>
      </div>

      <div className="divide-y divide-[var(--border-subtle)]">
        {folders.map((f) => {
          const usedPct = f.totalBytes > 0 ? (f.usedBytes / f.totalBytes) * 100 : 0;
          const unusedPct = f.totalBytes > 0 ? (f.unusedBytes / f.totalBytes) * 100 : 0;
          const barScale = Math.max(8, (f.totalBytes / maxBytes) * 100);

          return (
            <div
              key={f.folder}
              className="flex flex-col gap-3 px-5 py-4 transition-colors hover:bg-[var(--bg-hover)] lg:flex-row lg:items-center lg:justify-between"
            >
              <div className="flex min-w-0 flex-col gap-1 lg:w-64">
                <div className="flex items-center gap-2.5">
                  <Folder className="h-4 w-4 shrink-0 text-[#5B6EF5]" aria-hidden="true" />
                  <span className="truncate font-mono text-sm font-semibold text-[var(--text-primary)]">
                    {f.folder}
                  </span>
                </div>
                <div className="flex items-center gap-2 pl-6 text-xs text-[var(--text-muted)] tabular-nums">
                  <span>
                    {t.folders.total}: {f.totalCount}
                  </span>
                  <span aria-hidden="true">·</span>
                  <span className="text-[var(--text-success-soft)]">
                    {t.folders.usedShort}: {f.usedCount}
                  </span>
                  <span aria-hidden="true">·</span>
                  <span className="text-[var(--text-danger-soft)]">
                    {t.folders.unusedShort}: {f.unusedCount}
                  </span>
                </div>
              </div>

              <div className="flex flex-1 flex-col gap-1.5 lg:px-6">
                <div className="h-2.5 w-full overflow-hidden rounded-full bg-[var(--bg-canvas)]">
                  <div
                    className="flex h-full overflow-hidden rounded-full"
                    style={{ width: `${barScale}%` }}
                  >
                    <div
                      className="bg-[#22C55E]"
                      style={{ width: `${usedPct}%` }}
                      title={`${t.overview.usedModels}: ${formatBytes(f.usedBytes)}`}
                    />
                    <div
                      className="bg-[#EF4444]/85"
                      style={{ width: `${unusedPct}%` }}
                      title={`${t.overview.unusedModels}: ${formatBytes(f.unusedBytes)}`}
                    />
                  </div>
                </div>
                <div className="flex items-center justify-between text-xs font-mono tabular-nums text-[var(--text-secondary)]">
                  <span>
                    {t.folders.occupied}: {formatBytes(f.totalBytes)}
                  </span>
                  <span>
                    {t.folders.reclaimable}:{' '}
                    <span
                      className={
                        f.unusedBytes > 0
                          ? 'text-[var(--text-danger-soft)]'
                          : 'text-[var(--text-muted)]'
                      }
                    >
                      {formatBytes(f.unusedBytes)}
                    </span>
                  </span>
                </div>
              </div>

              <div className="flex items-center gap-2 shrink-0">
                {f.unusedCount > 0 && (
                  <button
                    type="button"
                    onClick={() => onOpenFolderInTab(f.folder, 'unused')}
                    className="inline-flex h-9 items-center gap-1.5 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-canvas)] px-3 text-xs font-medium text-[var(--text-primary)] transition-colors hover:border-[#5B6EF5]/50 hover:bg-[#5B6EF5]/15 whitespace-nowrap cursor-pointer"
                  >
                    <span>{t.folders.cleanAction(f.unusedCount)}</span>
                    <ArrowRight className="h-3.5 w-3.5" aria-hidden="true" />
                  </button>
                )}
                {f.usedCount > 0 && (
                  <button
                    type="button"
                    onClick={() => onOpenFolderInTab(f.folder, 'used')}
                    className="inline-flex h-9 items-center gap-1.5 rounded-lg border border-[var(--border-subtle)] bg-transparent px-3 text-xs font-medium text-[var(--text-secondary)] transition-colors hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)] whitespace-nowrap cursor-pointer"
                  >
                    <span>{t.folders.usedAction(f.usedCount)}</span>
                  </button>
                )}
              </div>
            </div>
          );
        })}
      </div>
    </div>
  );
};
