import React from 'react';
import { FileJson2, Boxes, Layers, FolderArchive } from 'lucide-react';
import type { ScanResult } from '../types/comfy';
import type { Strings } from '../utils/i18n';
import { formatBytes, formatNumber } from '../utils/scanner';

interface StatusOverviewProps {
  scan: ScanResult;
  onSelectTab?: (tab: 'unused' | 'used' | 'folders') => void;
  t: Strings;
}

export const StatusOverview: React.FC<StatusOverviewProps> = ({ scan, onSelectTab, t }) => {
  return (
    <section
      aria-label={t.overview.ariaLabel}
      className="grid grid-cols-1 divide-y divide-[var(--border-subtle)] rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)] sm:grid-cols-2 sm:divide-y-0 lg:grid-cols-4 lg:divide-x"
    >
      {/* JSON Workflows */}
      <div className="flex flex-col justify-between gap-2 p-4 sm:p-5">
        <div className="flex items-center justify-between text-xs font-medium text-[var(--text-secondary)]">
          <span>{t.overview.workflows}</span>
          <FileJson2 className="h-4 w-4 text-[var(--text-muted)]" aria-hidden="true" />
        </div>
        <div className="font-display text-2xl font-bold tabular-nums text-[var(--text-primary)]">
          {formatNumber(scan.workflowCount)}
        </div>
      </div>

      {/* Total Models */}
      <button
        type="button"
        onClick={() => onSelectTab?.('folders')}
        className="flex flex-col justify-between gap-2 p-4 text-left transition-colors hover:bg-[var(--bg-hover)] sm:p-5 cursor-pointer"
      >
        <div className="flex items-center justify-between text-xs font-medium text-[var(--text-secondary)]">
          <span>{t.overview.totalModels}</span>
          <Boxes className="h-4 w-4 text-[var(--text-muted)]" aria-hidden="true" />
        </div>
        <div className="flex items-baseline gap-2.5">
          <span className="font-display text-2xl font-bold tabular-nums text-[var(--text-primary)]">
            {formatNumber(scan.totalModelsCount)}
          </span>
          <span className="font-mono text-xs tabular-nums text-[var(--text-secondary)]">
            {formatBytes(scan.totalBytes)}
          </span>
        </div>
      </button>

      {/* Used Models */}
      <button
        type="button"
        onClick={() => onSelectTab?.('used')}
        className="flex flex-col justify-between gap-2 p-4 text-left transition-colors hover:bg-[var(--bg-hover)] sm:p-5 cursor-pointer"
      >
        <div className="flex items-center justify-between text-xs font-medium text-[var(--text-secondary)]">
          <span>{t.overview.usedModels}</span>
          <Layers className="h-4 w-4 text-[var(--text-muted)]" aria-hidden="true" />
        </div>
        <div className="flex items-baseline gap-2.5">
          <span className="font-display text-2xl font-bold tabular-nums text-[var(--text-primary)]">
            {formatNumber(scan.usedModelsCount)}
          </span>
          <span className="font-mono text-xs tabular-nums text-[var(--text-secondary)]">
            {formatBytes(scan.usedBytes)}
          </span>
        </div>
      </button>

      {/* Unused Models */}
      <button
        type="button"
        onClick={() => onSelectTab?.('unused')}
        className="flex flex-col justify-between gap-2 p-4 text-left transition-colors hover:bg-[var(--bg-hover)] sm:p-5 cursor-pointer"
      >
        <div className="flex items-center justify-between text-xs font-medium text-[var(--text-secondary)]">
          <span>{t.overview.unusedModels}</span>
          <FolderArchive className="h-4 w-4 text-[#5B6EF5]" aria-hidden="true" />
        </div>
        <div className="flex items-baseline gap-2.5">
          <span className="font-display text-2xl font-bold tabular-nums text-[var(--text-primary)]">
            {formatNumber(scan.unusedModelsCount)}
          </span>
          <span className="font-mono text-xs tabular-nums text-[var(--text-accent-soft)]">
            {formatBytes(scan.unusedBytes)}
          </span>
        </div>
      </button>
    </section>
  );
};
