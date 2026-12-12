import { createContext, useContext, useEffect, useId, useRef, useState } from 'react'

const baseField = 'w-full rounded-xl border border-slate-200 bg-white px-3 py-2.5 text-slate-800 outline-none transition focus:border-accent focus:ring-4 focus:ring-accent-light disabled:bg-slate-100'

export function Button({ children, variant = 'primary', loading = false, className = '', ...props }) {
  const variants = { primary: 'bg-accent text-white hover:brightness-105', secondary: 'border border-slate-200 bg-white text-navy hover:bg-slate-50', danger: 'bg-rose-600 text-white hover:bg-rose-700', ghost: 'text-slate-600 hover:bg-slate-100' }
  return <button className={`inline-flex items-center justify-center gap-2 rounded-xl px-4 py-2.5 font-semibold transition disabled:cursor-not-allowed disabled:opacity-55 ${variants[variant]} ${className}`} disabled={loading || props.disabled} {...props}>{loading && <Spinner size="sm" />}{children}</button>
}

export function Input({ label, id, error, className = '', ...props }) {
  const fieldId = id || props.name
  return <label htmlFor={fieldId} className="block text-sm font-semibold text-slate-700">{label}<input id={fieldId} className={`${baseField} mt-1.5 ${error ? 'border-rose-400' : ''} ${className}`} aria-invalid={Boolean(error)} {...props} />{error && <span className="mt-1 block text-xs text-rose-600">{error}</span>}</label>
}

export function Select({ label, id, children, ...props }) { const fieldId = id || props.name; return <label htmlFor={fieldId} className="block text-sm font-semibold text-slate-700">{label}<select id={fieldId} className={`${baseField} mt-1.5`} {...props}>{children}</select></label> }
export function Textarea({ label, id, ...props }) { const fieldId = id || props.name; return <label htmlFor={fieldId} className="block text-sm font-semibold text-slate-700">{label}<textarea id={fieldId} className={`${baseField} mt-1.5`} {...props} /></label> }
export function Card({ children, className = '' }) { return <section className={`rounded-2xl border border-slate-100 bg-white p-5 shadow-sm sm:p-6 ${className}`}>{children}</section> }

const badgeStyle = { Pending: 'bg-amber-50 text-amber-700', Accepted: 'bg-emerald-50 text-emerald-700', Rejected: 'bg-rose-50 text-rose-700', Cancelled: 'bg-slate-100 text-slate-600', Completed: 'bg-indigo-50 text-indigo-700', Scheduled: 'bg-blue-50 text-blue-700', InProgress: 'bg-violet-50 text-violet-700', Open: 'bg-amber-50 text-amber-700', Resolved: 'bg-emerald-50 text-emerald-700', Dismissed: 'bg-slate-100 text-slate-600', active: 'bg-emerald-50 text-emerald-700', suspended: 'bg-rose-50 text-rose-700' }
export function Badge({ children }) { return <span className={`inline-flex rounded-full px-2.5 py-1 text-xs font-semibold ${badgeStyle[children] || 'bg-slate-100 text-slate-600'}`}>{children}</span> }

export function Avatar({ name = '', src = '', size = 'md' }) { const sizes = { sm: 'h-8 w-8 text-xs', md: 'h-11 w-11 text-sm', lg: 'h-20 w-20 text-2xl' }; const initials = name.split(/\s+/).filter(Boolean).slice(0, 2).map((part) => part[0]).join('').toUpperCase() || '?'; return src ? <img src={src} alt={`${name} avatar`} className={`${sizes[size]} rounded-full object-cover`} /> : <span aria-label={`${name} initials`} className={`inline-grid shrink-0 place-items-center rounded-full bg-accent-light font-bold text-accent ${sizes[size]}`}>{initials}</span> }

export function Spinner({ size = 'md' }) { return <span role="status" aria-label="Loading" className={`inline-block animate-spin rounded-full border-2 border-current border-r-transparent ${size === 'sm' ? 'h-4 w-4' : 'h-7 w-7'}`} /> }
export function EmptyState({ title, description, action }) { return <div className="rounded-2xl border border-dashed border-slate-300 bg-white p-10 text-center"><h3 className="font-semibold text-navy">{title}</h3>{description && <p className="mt-2 text-sm text-slate-500">{description}</p>}{action && <div className="mt-5">{action}</div>}</div> }
export function ErrorMessage({ error, onRetry }) { return <div role="alert" className="rounded-xl border border-rose-100 bg-rose-50 p-4 text-sm text-rose-700"><span>{typeof error === 'string' ? error : error?.message || 'Could not load this information.'}</span>{onRetry && <button className="ml-3 font-semibold underline" onClick={onRetry}>Try again</button>}</div> }

export function Modal({ open, title, onClose, children, footer }) {
  const dialogRef = useRef(null)
  const titleId = useId()
  useEffect(() => {
    if (!open) return undefined
    const previous = document.activeElement
    const dialog = dialogRef.current
    dialog?.focus()
    const keydown = (event) => {
      if (event.key === 'Escape') onClose?.()
      if (event.key === 'Tab' && dialog) {
        const items = [...dialog.querySelectorAll('button:not([disabled]), input:not([disabled]), textarea:not([disabled]), select:not([disabled]), a[href], [tabindex="0"]')]
        if (!items.length) { event.preventDefault(); return }
        if (event.shiftKey && (document.activeElement === items[0] || document.activeElement === dialog)) { event.preventDefault(); items.at(-1).focus() }
        else if (!event.shiftKey && document.activeElement === items.at(-1)) { event.preventDefault(); items[0].focus() }
      }
    }
    document.addEventListener('keydown', keydown)
    return () => { document.removeEventListener('keydown', keydown); previous?.focus?.() }
  }, [open, onClose])
  if (!open) return null
  return <div className="fixed inset-0 z-50 grid place-items-center bg-navy/50 p-4" onMouseDown={(event) => { if (event.target === event.currentTarget) onClose?.() }}><section ref={dialogRef} tabIndex={-1} role="dialog" aria-modal="true" aria-labelledby={titleId} className="w-full max-w-lg rounded-2xl bg-white p-6 shadow-2xl"><div className="mb-5 flex items-center justify-between"><h2 id={titleId} className="text-xl font-bold text-navy">{title}</h2><button aria-label="Close dialog" className="rounded-lg p-2 text-slate-500 hover:bg-slate-100" onClick={onClose}>×</button></div><div>{children}</div>{footer && <div className="mt-6 flex justify-end gap-3">{footer}</div>}</section></div>
}

export function ConfirmDialog({ open, title = 'Are you sure?', description, confirmLabel = 'Confirm', onConfirm, onCancel, destructive = true }) { return <Modal open={open} title={title} onClose={onCancel} footer={<><Button variant="secondary" onClick={onCancel}>Cancel</Button><Button variant={destructive ? 'danger' : 'primary'} onClick={onConfirm}>{confirmLabel}</Button></>}><p className="text-sm text-slate-600">{description}</p></Modal> }

const ToastContext = createContext(() => {})
export function ToastProvider({ children }) {
  const [toasts, setToasts] = useState([])
  const toast = (message, kind = 'success') => { const id = Date.now() + Math.random(); setToasts((items) => [...items, { id, message, kind }]); window.setTimeout(() => setToasts((items) => items.filter((item) => item.id !== id)), 4000) }
  return <ToastContext.Provider value={toast}>{children}<div aria-live="polite" className="fixed bottom-4 right-4 z-[70] space-y-2">{toasts.map((item) => <div key={item.id} className={`rounded-xl px-4 py-3 text-sm font-medium text-white shadow-lg ${item.kind === 'error' ? 'bg-rose-700' : 'bg-navy'}`}>{item.message}</div>)}</div></ToastContext.Provider>
}
export const useToast = () => useContext(ToastContext)

export function StarRating({ value = 0, onChange, label = 'Rating' }) { return <div role={onChange ? 'radiogroup' : 'img'} aria-label={`${label}: ${value} out of 5`} className="flex gap-1">{[1, 2, 3, 4, 5].map((star) => onChange ? <button key={star} type="button" role="radio" aria-checked={star === value} aria-label={`${star} star${star > 1 ? 's' : ''}`} onClick={() => onChange(star)} className={`text-xl ${star <= value ? 'text-amber-400' : 'text-slate-300'}`}>★</button> : <span key={star} className={`text-xl ${star <= value ? 'text-amber-400' : 'text-slate-300'}`}>★</span>)}</div> }
export function SkillChip({ children }) { return <span className="inline-flex rounded-full bg-accent-light px-3 py-1 text-sm font-medium text-accent">{children}</span> }
export function MatchScoreRing({ score = 0 }) { return <div aria-label={`Compatibility score ${score}%`} className="grid h-14 w-14 place-items-center rounded-full border-[5px] border-accent bg-white text-sm font-bold text-navy">{score}%</div> }

export function Pagination({ page, pageSize = 20, total, onChange }) { const pages = Math.max(1, Math.ceil(total / pageSize)); return <nav aria-label="Pagination" className="flex items-center justify-between gap-3"><span className="text-sm text-slate-500">Page {page} of {pages} · {total} results</span><div className="flex gap-2"><Button variant="secondary" disabled={page <= 1} onClick={() => onChange(page - 1)}>Previous</Button><Button variant="secondary" disabled={page >= pages} onClick={() => onChange(page + 1)}>Next</Button></div></nav> }
