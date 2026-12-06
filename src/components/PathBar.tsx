import React from 'react';
import { Folder, FolderOpen, Loader2, Play, Workflow, X } from 'lucide-react';
import type { Strings } from '../utils/i18n';

interface PathBarProps {
  pathValue: string;
  onPathChange: (val: string) => void;
  onScanByPath: () => void;
  onPickFolder: () => void;
  onOpenSubfolder: (target: 'workflows' | 'models') => void;
  isScanning: boolean;
  scanProgressText?: string;
  t: Strings;
}

export const PathBar: React.FC<PathBarProps> = ({
  pathValue,
  onPathChange,
  onScanByPath,
  onPickFolder,
  onOpenSubfolder,
  isScanning,
  scanProgressText,
  t,
}) => {
  const handleKeyDown = (e: React.KeyboardEvent<HTMLInputElement>) => {
    if (e.key === 'Enter' && !isScanning) {
      onScanByPath();
    }
  };

  return (
    <section className="rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)] p-4 sm:p-5">
      <div className="flex flex-col gap-3 lg:flex-row lg:items-center">
        <div className="relative flex flex-1 items-center">
          <label htmlFor="comfy-path-input" className="sr-only">
            {t.pathBar.label}
          </label>
          <input
            id="comfy-path-input"
            type="text"
            value={pathValue}
            onChange={(e) => onPathChange(e.target.value)}
            onKeyDown={handleKeyDown}
            placeholder={t.pathBar.placeholder}
            spellCheck={false}
            autoComplete="off"
            className="h-11 w-full rounded-lg border border-[var(--border-strong)] bg-[var(--bg-canvas)] pl-4 pr-10 font-mono text-sm leading-normal text-[var(--text-primary)] placeholder-[var(--text-muted)] transition-colors focus:border-[#5B6EF5] focus:outline-none focus:ring-2 focus:ring-[#5B6EF5]/25"
          />
          {pathValue.length > 0 && (
            <button
              type="button"
              onClick={() => onPathChange('')}
              aria-label={t.pathBar.clearPath}
              className="absolute right-2.5 flex h-7 w-7 items-center justify-center rounded-md text-[var(--text-muted)] transition-colors hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)] cursor-pointer"
            >
              <X className="h-4 w-4" />
            </button>
          )}
        </div>

        <div className="flex flex-wrap items-center gap-2 shrink-0">
          {/* Quick-open Workflows folder icon button with hover tooltip */}
          <div className="group/wf relative">
            <button
              type="button"
              onClick={() => onOpenSubfolder('workflows')}
              aria-label={t.pathBar.openWorkflowsTooltip}
              title={t.pathBar.openWorkflowsTooltip}
              className="flex h-11 w-11 items-center justify-center rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] text-[var(--text-primary)] transition-colors hover:border-[#5B6EF5] hover:bg-[var(--bg-hover)] hover:text-[#8190FA] cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5]"
            >
              <Workflow className="h-[18px] w-[18px]" aria-hidden="true" />
            </button>
            <span
              role="tooltip"
              className="pointer-events-none absolute left-1/2 top-[calc(100%+6px)] z-40 -translate-x-1/2 whitespace-nowrap rounded-lg border border-[var(--border-strong)] bg-[var(--bg-elevated)] px-2.5 py-1 text-xs font-medium text-[var(--text-primary)] opacity-0 shadow-xl transition-opacity duration-150 group-hover/wf:opacity-100"
            >
              {t.pathBar.openWorkflowsTooltip}
            </span>
          </div>

          {/* Quick-open Models folder icon button with hover tooltip */}
          <div className="group/mod relative">
            <button
              type="button"
              onClick={() => onOpenSubfolder('models')}
              aria-label={t.pathBar.openModelsTooltip}
              title={t.pathBar.openModelsTooltip}
              className="flex h-11 w-11 items-center justify-center rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] text-[#8190FA] transition-colors hover:border-[#5B6EF5] hover:bg-[var(--bg-hover)] hover:text-[#5B6EF5] cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5]"
            >
              <Folder className="h-[18px] w-[18px] fill-current/15" aria-hidden="true" />
            </button>
            <span
              role="tooltip"
              className="pointer-events-none absolute left-1/2 top-[calc(100%+6px)] z-40 -translate-x-1/2 whitespace-nowrap rounded-lg border border-[var(--border-strong)] bg-[var(--bg-elevated)] px-2.5 py-1 text-xs font-medium text-[var(--text-primary)] opacity-0 shadow-xl transition-opacity duration-150 group-hover/mod:opacity-100"
            >
              {t.pathBar.openModelsTooltip}
            </span>
          </div>

          <button
            type="button"
            onClick={onPickFolder}
            disabled={isScanning}
            className="inline-flex h-11 items-center justify-center gap-2 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-4 text-sm font-medium text-[var(--text-primary)] transition-colors hover:bg-[var(--bg-btn-secondary-hover)] disabled:opacity-50 whitespace-nowrap shrink-0 cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5]"
          >
            <FolderOpen className="h-4 w-4 text-[var(--text-secondary)]" aria-hidden="true" />
            <span>{t.pathBar.browse}</span>
          </button>

          <button
            type="button"
            onClick={onScanByPath}
            disabled={isScanning}
            className="inline-flex h-11 items-center justify-center gap-2 rounded-lg bg-[#5B6EF5] px-5 text-sm font-semibold text-white transition-colors hover:bg-[#6E7FF8] disabled:opacity-50 whitespace-nowrap shrink-0 cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#8190FA]"
          >
            {isScanning ? (
              <Loader2 className="h-4 w-4 animate-spin" aria-hidden="true" />
            ) : (
              <Play className="h-4 w-4 fill-current" aria-hidden="true" />
            )}
            <span>{isScanning ? t.pathBar.scanning : t.pathBar.scan}</span>
          </button>
        </div>
      </div>

      {isScanning && scanProgressText && (
        <p className="mt-2.5 text-xs text-[var(--text-secondary)] font-mono">{scanProgressText}</p>
      )}
    </section>
  );
};
