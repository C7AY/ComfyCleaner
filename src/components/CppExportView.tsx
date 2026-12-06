import React, { useEffect, useState } from 'react';
import { Check, Copy, Download, FileCode2, Image as ImageIcon, Loader2, Terminal } from 'lucide-react';
import type { Strings } from '../utils/i18n';

interface CppSourcePayload {
  cmakeLists: string;
  mainCpp: string;
  resourceRc: string;
}

interface CppExportViewProps {
  t: Strings;
}

export const CppExportView: React.FC<CppExportViewProps> = ({ t }) => {
  const [sources, setSources] = useState<CppSourcePayload | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);
  const [activeFile, setActiveFile] = useState<'mainCpp' | 'cmakeLists' | 'resourceRc'>('mainCpp');
  const [copied, setCopied] = useState(false);

  useEffect(() => {
    let active = true;
    (async () => {
      try {
        const res = await fetch('/api/cpp-source');
        if (!res.ok) throw new Error('Failed to load C++ source');
        const data = (await res.json()) as CppSourcePayload;
        if (active) setSources(data);
      } catch (err) {
        if (active) setError(err instanceof Error ? err.message : 'Load error');
      } finally {
        if (active) setLoading(false);
      }
    })();
    return () => {
      active = false;
    };
  }, []);

  const currentCode = sources
    ? activeFile === 'mainCpp'
      ? sources.mainCpp
      : activeFile === 'cmakeLists'
      ? sources.cmakeLists
      : sources.resourceRc
    : '';

  const handleCopy = async () => {
    if (!currentCode) return;
    await navigator.clipboard.writeText(currentCode);
    setCopied(true);
    setTimeout(() => setCopied(false), 2000);
  };

  const handleDownload = (filename: string, content: string) => {
    const blob = new Blob([content], { type: 'text/plain;charset=utf-8' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = filename;
    document.body.appendChild(a);
    a.click();
    a.remove();
    URL.revokeObjectURL(url);
  };

  return (
    <section className="space-y-4">
      {/* Build instructions & file downloads */}
      <div className="flex flex-col gap-4 rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)] p-5 lg:flex-row lg:items-center lg:justify-between">
        <div className="space-y-1.5">
          <div className="flex items-center gap-2 text-sm font-semibold text-[var(--text-primary)]">
            <Terminal className="h-4 w-4 text-[#5B6EF5]" aria-hidden="true" />
            <span>{t.cpp.title}</span>
          </div>
          <p className="text-xs leading-relaxed text-[var(--text-secondary)]">{t.cpp.desc}</p>
          <pre className="mt-2 inline-block rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-canvas)] px-3 py-2 font-mono text-xs text-[var(--text-code)]">
            cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --config Release
          </pre>
        </div>

        {sources && (
          <div className="flex flex-wrap items-center gap-2 shrink-0">
            <button
              type="button"
              onClick={() => handleDownload('CMakeLists.txt', sources.cmakeLists)}
              className="inline-flex h-10 items-center gap-2 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3.5 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
            >
              <Download className="h-3.5 w-3.5 text-[var(--text-secondary)]" />
              <span>CMakeLists.txt</span>
            </button>
            <button
              type="button"
              onClick={() => handleDownload('resource.rc', sources.resourceRc)}
              className="inline-flex h-10 items-center gap-2 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3.5 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
            >
              <Download className="h-3.5 w-3.5 text-[var(--text-secondary)]" />
              <span>src/resource.rc</span>
            </button>
            <a
              href="/api/cpp-icon"
              download="app_icon.ico"
              className="inline-flex h-10 items-center gap-2 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-3.5 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
            >
              <ImageIcon className="h-3.5 w-3.5 text-[var(--text-secondary)]" />
              <span>assets/app_icon.ico</span>
            </a>
            <button
              type="button"
              onClick={() => handleDownload('main.cpp', sources.mainCpp)}
              className="inline-flex h-10 items-center gap-2 rounded-lg bg-[#5B6EF5] px-4 text-xs font-semibold text-white hover:bg-[#6E7FF8] cursor-pointer"
            >
              <Download className="h-3.5 w-3.5" />
              <span>src/main.cpp</span>
            </button>
          </div>
        )}
      </div>

      {/* Code Viewer */}
      <div className="overflow-hidden rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-surface)]">
        <div className="flex flex-wrap items-center justify-between gap-3 border-b border-[var(--border-subtle)] bg-[var(--bg-elevated)] px-4 py-2.5">
          <div className="flex items-center gap-1.5">
            <button
              type="button"
              onClick={() => setActiveFile('mainCpp')}
              className={`inline-flex h-8 items-center gap-1.5 rounded-md border px-3 font-mono text-xs font-medium transition-colors cursor-pointer ${
                activeFile === 'mainCpp'
                  ? 'border-[#5B6EF5] bg-[var(--bg-nav-active)] text-[var(--text-primary)]'
                  : 'border-transparent text-[var(--text-secondary)] hover:text-[var(--text-primary)]'
              }`}
            >
              <FileCode2 className="h-3.5 w-3.5 text-[#5B6EF5]" />
              <span>src/main.cpp</span>
            </button>
            <button
              type="button"
              onClick={() => setActiveFile('cmakeLists')}
              className={`inline-flex h-8 items-center gap-1.5 rounded-md border px-3 font-mono text-xs font-medium transition-colors cursor-pointer ${
                activeFile === 'cmakeLists'
                  ? 'border-[#5B6EF5] bg-[var(--bg-nav-active)] text-[var(--text-primary)]'
                  : 'border-transparent text-[var(--text-secondary)] hover:text-[var(--text-primary)]'
              }`}
            >
              <FileCode2 className="h-3.5 w-3.5 text-[#5B6EF5]" />
              <span>CMakeLists.txt</span>
            </button>
            <button
              type="button"
              onClick={() => setActiveFile('resourceRc')}
              className={`inline-flex h-8 items-center gap-1.5 rounded-md border px-3 font-mono text-xs font-medium transition-colors cursor-pointer ${
                activeFile === 'resourceRc'
                  ? 'border-[#5B6EF5] bg-[var(--bg-nav-active)] text-[var(--text-primary)]'
                  : 'border-transparent text-[var(--text-secondary)] hover:text-[var(--text-primary)]'
              }`}
            >
              <FileCode2 className="h-3.5 w-3.5 text-[#5B6EF5]" />
              <span>src/resource.rc</span>
            </button>
          </div>

          <button
            type="button"
            onClick={handleCopy}
            disabled={!currentCode}
            className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-canvas)] px-3 text-xs font-medium text-[var(--text-code)] hover:bg-[var(--bg-hover)] cursor-pointer"
          >
            {copied ? <Check className="h-3.5 w-3.5 text-[#22C55E]" /> : <Copy className="h-3.5 w-3.5" />}
            <span>{copied ? t.cpp.copied : t.cpp.copyCode}</span>
          </button>
        </div>

        {loading ? (
          <div className="flex items-center gap-2 p-8 text-sm text-[var(--text-secondary)]">
            <Loader2 className="h-4 w-4 animate-spin text-[#5B6EF5]" />
            <span>{t.cpp.loading}</span>
          </div>
        ) : error ? (
          <div className="p-8 text-sm text-[var(--text-danger-soft)]">{error}</div>
        ) : (
          <pre className="max-h-[600px] overflow-auto bg-[var(--bg-canvas)] p-5 font-mono text-xs leading-relaxed text-[var(--text-code)]">
            <code>{currentCode}</code>
          </pre>
        )}
      </div>
    </section>
  );
};
