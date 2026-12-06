import React from 'react';
import { FolderSearch, Settings } from 'lucide-react';
import type { TabView } from '../types/comfy';
import type { Strings } from '../utils/i18n';

interface TopBarProps {
  activeTab: TabView;
  onTabChange: (tab: TabView) => void;
  onQuickPickFolder: () => void;
  onOpenSettings: () => void;
  isScanning: boolean;
  unusedCount?: number;
  usedCount?: number;
  foldersCount?: number;
  t: Strings;
}

export const TopBar: React.FC<TopBarProps> = ({
  activeTab,
  onTabChange,
  onQuickPickFolder,
  onOpenSettings,
  isScanning,
  unusedCount,
  usedCount,
  foldersCount,
  t,
}) => {
  const navItems: Array<{ id: TabView; label: string; count?: number }> = [
    { id: 'unused', label: t.nav.unused, count: unusedCount },
    { id: 'used', label: t.nav.used, count: usedCount },
    { id: 'folders', label: t.nav.folders, count: foldersCount },
    { id: 'cpp', label: t.nav.cpp },
  ];

  return (
    <header className="border-b border-[var(--border-subtle)] bg-[var(--bg-header)] backdrop-blur-sm">
      <div className="mx-auto flex h-16 max-w-[1440px] items-center justify-between gap-6 px-4 sm:px-6 lg:px-8">
        {/* Zone 1: Brand Title + App Icon */}
        <a
          href="#top"
          onClick={(e) => {
            e.preventDefault();
            onTabChange('unused');
          }}
          className="inline-flex items-center gap-2.5 font-display text-lg font-bold tracking-tight text-[var(--text-primary)] whitespace-nowrap shrink-0"
        >
          <img
            src="/assets/aistudio/Frame_17_36d52dca.png"
            alt="ComfyCleaner"
            className="h-7 w-7 rounded-lg object-cover"
          />
          <span>ComfyCleaner</span>
        </a>

        {/* Zone 2: Clean Single-Line Navigation Links */}
        <nav className="flex items-center gap-2 overflow-x-auto" aria-label={t.nav.ariaLabel}>
          {navItems.map((item) => {
            const isActive = activeTab === item.id;
            return (
              <button
                key={item.id}
                type="button"
                onClick={() => onTabChange(item.id)}
                className={`inline-flex h-9 items-center rounded-lg border px-3.5 text-sm font-medium transition-colors whitespace-nowrap shrink-0 cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5] ${
                  isActive
                    ? 'border-[#5B6EF5]/80 bg-[var(--bg-nav-active)] text-[var(--text-primary)] shadow-sm'
                    : 'border-transparent text-[var(--text-secondary)] hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)]'
                }`}
              >
                <span>{item.label}</span>
                {typeof item.count === 'number' && (
                  <span
                    className={`ml-2 font-mono text-xs tabular-nums ${
                      isActive ? 'text-[var(--text-accent-soft)]' : 'text-[var(--text-muted)]'
                    }`}
                  >
                    {item.count}
                  </span>
                )}
              </button>
            );
          })}
        </nav>

        {/* Zone 3: Settings Gear Icon + Primary Action */}
        <div className="flex items-center gap-2 shrink-0">
          <div className="group/tip relative">
            <button
              type="button"
              onClick={onOpenSettings}
              aria-label={t.nav.settings}
              title={t.nav.settings}
              className="flex h-10 w-10 items-center justify-center rounded-xl border border-[var(--border-strong)] bg-[var(--bg-elevated)] text-[var(--text-primary)] transition-colors hover:border-[#5B6EF5]/70 hover:bg-[var(--bg-hover)] hover:text-white shrink-0 cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#5B6EF5]"
            >
              <Settings className="h-[18px] w-[18px]" aria-hidden="true" />
            </button>
            <span
              role="tooltip"
              className="pointer-events-none absolute right-0 top-[calc(100%+6px)] z-40 whitespace-nowrap rounded-lg border border-[var(--border-strong)] bg-[var(--bg-elevated)] px-2.5 py-1 text-xs font-medium text-[var(--text-primary)] opacity-0 shadow-xl transition-opacity duration-150 group-hover/tip:opacity-100"
            >
              {t.nav.settings}
            </span>
          </div>

          <button
            type="button"
            onClick={onQuickPickFolder}
            disabled={isScanning}
            className="inline-flex h-10 items-center gap-2 rounded-lg bg-[#5B6EF5] px-4 text-sm font-medium text-white transition-colors hover:bg-[#6E7FF8] disabled:opacity-50 whitespace-nowrap shrink-0 cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#8190FA]"
          >
            <FolderSearch className="h-4 w-4" aria-hidden="true" />
            <span>{t.nav.pickFolder}</span>
          </button>
        </div>
      </div>
    </header>
  );
};
