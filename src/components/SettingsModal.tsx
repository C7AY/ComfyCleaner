import React, { useEffect, useId, useRef, useState } from 'react';
import { Check, ChevronDown, X } from 'lucide-react';
import type { AppLanguage, AppTheme } from '../types/comfy';
import type { Strings } from '../utils/i18n';

interface SettingsModalProps {
  isOpen: boolean;
  themePref: AppTheme;
  langPref: AppLanguage;
  onThemeChange: (theme: AppTheme) => void;
  onLangChange: (lang: AppLanguage) => void;
  onClose: () => void;
  t: Strings;
}

interface DropdownOption<T extends string> {
  value: T;
  label: string;
}

interface ThemedDropdownProps<T extends string> {
  label: string;
  value: T;
  options: Array<DropdownOption<T>>;
  onChange: (value: T) => void;
}

function ThemedDropdown<T extends string>({
  label,
  value,
  options,
  onChange,
}: ThemedDropdownProps<T>) {
  const [open, setOpen] = useState(false);
  const rootRef = useRef<HTMLDivElement | null>(null);
  const labelId = useId();
  const listId = useId();

  useEffect(() => {
    if (!open) return;
    const handleOutside = (e: MouseEvent) => {
      if (rootRef.current && !rootRef.current.contains(e.target as Node)) {
        setOpen(false);
      }
    };
    const handleKey = (e: KeyboardEvent) => {
      if (e.key === 'Escape') {
        e.stopPropagation();
        setOpen(false);
      }
    };
    document.addEventListener('mousedown', handleOutside);
    document.addEventListener('keydown', handleKey);
    return () => {
      document.removeEventListener('mousedown', handleOutside);
      document.removeEventListener('keydown', handleKey);
    };
  }, [open]);

  const currentOption = options.find((opt) => opt.value === value) || options[0];

  return (
    <div className="space-y-1.5" ref={rootRef}>
      <span id={labelId} className="block text-xs font-semibold text-[var(--text-primary)]">
        {label}
      </span>

      <div className="relative">
        <button
          type="button"
          aria-labelledby={labelId}
          aria-haspopup="listbox"
          aria-expanded={open}
          aria-controls={listId}
          onClick={() => setOpen((prev) => !prev)}
          className={`flex h-11 w-full items-center justify-between rounded-xl border bg-[var(--bg-elevated)] pl-3.5 pr-3.5 text-left text-sm text-[var(--text-primary)] transition-colors cursor-pointer focus:outline-none ${
            open
              ? 'border-[#5B6EF5] ring-2 ring-[#5B6EF5]/25'
              : 'border-[var(--border-strong)] hover:border-[#5B6EF5]/70'
          }`}
        >
          <span className="truncate">{currentOption.label}</span>
          <ChevronDown
            className={`h-4 w-4 shrink-0 text-[#5B6EF5] transition-transform duration-150 ${
              open ? 'rotate-180' : ''
            }`}
            aria-hidden="true"
          />
        </button>

        {open && (
          <ul
            id={listId}
            role="listbox"
            aria-labelledby={labelId}
            className="absolute left-0 right-0 top-[calc(100%+6px)] z-50 space-y-0.5 rounded-xl border border-[var(--border-strong)] bg-[var(--bg-elevated)] p-1.5 shadow-2xl"
          >
            {options.map((opt) => {
              const selected = opt.value === value;
              return (
                <li key={opt.value} role="option" aria-selected={selected}>
                  <button
                    type="button"
                    onClick={() => {
                      onChange(opt.value);
                      setOpen(false);
                    }}
                    className={`flex w-full items-center justify-between rounded-lg px-3 py-2 text-left text-sm transition-colors cursor-pointer ${
                      selected
                        ? 'bg-[var(--bg-nav-active)] font-medium text-[var(--text-primary)]'
                        : 'text-[var(--text-secondary)] hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)]'
                    }`}
                  >
                    <span className="truncate">{opt.label}</span>
                    {selected && (
                      <Check className="h-4 w-4 shrink-0 text-[#5B6EF5]" aria-hidden="true" />
                    )}
                  </button>
                </li>
              );
            })}
          </ul>
        )}
      </div>
    </div>
  );
}

export const SettingsModal: React.FC<SettingsModalProps> = ({
  isOpen,
  themePref,
  langPref,
  onThemeChange,
  onLangChange,
  onClose,
  t,
}) => {
  if (!isOpen) return null;

  const themeOptions: Array<DropdownOption<AppTheme>> = [
    { value: 'auto', label: t.settings.themeAuto },
    { value: 'light', label: t.settings.themeLight },
    { value: 'dark', label: t.settings.themeDark },
  ];

  const langOptions: Array<DropdownOption<AppLanguage>> = [
    { value: 'auto', label: t.settings.langAuto },
    { value: 'ru', label: t.settings.langRu },
    { value: 'en', label: t.settings.langEn },
  ];

  return (
    <div
      className="fixed inset-0 z-50 flex items-center justify-center bg-black/65 p-4 backdrop-blur-[2px]"
      onClick={onClose}
      role="dialog"
      aria-modal="true"
      aria-label={t.settings.windowTitle}
    >
      <div
        className="w-full max-w-[448px] rounded-xl border border-[var(--border-strong)] bg-[var(--bg-surface)] text-[var(--text-primary)] shadow-2xl"
        onClick={(e) => e.stopPropagation()}
      >
        {/* Window-style header */}
        <div className="flex items-center justify-between rounded-t-xl border-b border-[var(--border-subtle)] px-5 py-3.5">
          <div className="flex items-center gap-2.5">
            <img
              src="/assets/aistudio/Frame_17_36d52dca.png"
              alt="ComfyCleaner"
              className="h-5 w-5 rounded object-cover"
            />
            <span className="text-xs font-medium text-[var(--text-secondary)]">
              {t.settings.windowTitle}
            </span>
          </div>
          <button
            type="button"
            onClick={onClose}
            aria-label={t.deleteModal.closeAria}
            className="flex h-7 w-7 items-center justify-center rounded-md text-[var(--text-secondary)] transition-colors hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)] cursor-pointer"
          >
            <X className="h-4 w-4" />
          </button>
        </div>

        {/* Body matching reference screenshot layout */}
        <div className="space-y-5 px-6 py-6">
          <div className="space-y-1.5">
            <h2 className="font-display text-lg font-bold tracking-tight text-[var(--text-primary)]">
              {t.settings.heading}
            </h2>
            <p className="text-xs leading-relaxed text-[var(--text-secondary)]">
              {t.settings.subtitle}
            </p>
          </div>

          <div className="space-y-4">
            <ThemedDropdown
              label={t.settings.themeLabel}
              value={themePref}
              options={themeOptions}
              onChange={onThemeChange}
            />

            <ThemedDropdown
              label={t.settings.langLabel}
              value={langPref}
              options={langOptions}
              onChange={onLangChange}
            />
          </div>

          <div className="flex justify-end pt-2">
            <button
              type="button"
              onClick={onClose}
              className="inline-flex h-10 min-w-[124px] items-center justify-center rounded-xl bg-[#5B6EF5] px-6 text-sm font-semibold text-white transition-colors hover:bg-[#6E7FF8] cursor-pointer focus-visible:outline-none focus-visible:ring-2 focus-visible:ring-[#8190FA]"
            >
              {t.settings.done}
            </button>
          </div>
        </div>
      </div>
    </div>
  );
};
