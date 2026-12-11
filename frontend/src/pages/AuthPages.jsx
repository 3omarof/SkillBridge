import { useState } from 'react'
import { Link, useLocation, useNavigate } from 'react-router-dom'
import { extractApiError } from '../api/errors'
import { useAuth } from '../context/AuthContext'

function AuthShell({ title, subtitle, children, footer }) {
  return <main className="grid min-h-screen bg-slate-50 lg:grid-cols-[1.1fr_.9fr]">
    <section className="hidden flex-col justify-between bg-navy p-12 text-white lg:flex"><Link className="text-xl font-bold" to="/">SkillBridge</Link><div><p className="mb-3 text-sm font-semibold uppercase tracking-widest text-violet-300">Teach what you know. Learn what you love.</p><h1 className="max-w-xl text-5xl font-bold leading-tight">Make skills go further, together.</h1></div><p className="text-sm text-slate-300">A community built around the value you can share.</p></section>
    <section className="grid place-items-center p-6"><div className="w-full max-w-md rounded-3xl bg-white p-8 shadow-xl shadow-slate-200/70 sm:p-10"><Link className="mb-8 inline-block font-bold text-navy lg:hidden" to="/">SkillBridge</Link><h2 className="text-3xl font-bold text-navy">{title}</h2><p className="mb-8 mt-2 text-slate-500">{subtitle}</p>{children}<p className="mt-6 text-center text-sm text-slate-500">{footer}</p></div></section>
  </main>
}

function AuthField({ label, type = 'text', value, onChange, autoComplete }) {
  return <label className="mb-4 block text-sm font-semibold text-slate-700">{label}<input required type={type} autoComplete={autoComplete} value={value} onChange={onChange} className="mt-2 w-full rounded-xl border border-slate-200 bg-white px-4 py-3 font-normal outline-none transition focus:border-accent focus:ring-4 focus:ring-accent-light" /></label>
}

export function LoginPage() {
  const { login, authNotice, clearAuthNotice } = useAuth()
  const navigate = useNavigate(); const location = useLocation()
  const [form, setForm] = useState({ email: '', password: '' }); const [error, setError] = useState(''); const [busy, setBusy] = useState(false)
  const change = (key) => (event) => setForm((current) => ({ ...current, [key]: event.target.value }))
  async function submit(event) { event.preventDefault(); setError(''); if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(form.email)) { setError('Enter a valid email address.'); return } if (form.password.length < 8) { setError('Password must be at least 8 characters.'); return } setBusy(true); clearAuthNotice(); try { await login(form.email, form.password); navigate(location.state?.from || '/dashboard', { replace: true }) } catch (failure) { setError(extractApiError(failure).message) } finally { setBusy(false) } }
  return <AuthShell title="Welcome back" subtitle="Sign in to continue your skill exchange." footer={<>New to SkillBridge? <Link className="font-semibold text-accent" to="/register">Create an account</Link></>}>
    {authNotice && <p role="alert" className="mb-4 rounded-xl bg-rose-50 p-3 text-sm text-rose-700">{authNotice}</p>}{error && <p role="alert" className="mb-4 rounded-xl bg-rose-50 p-3 text-sm text-rose-700">{error}</p>}
    <form onSubmit={submit} noValidate><AuthField label="Email" type="email" autoComplete="email" value={form.email} onChange={change('email')} /><AuthField label="Password" type="password" autoComplete="current-password" value={form.password} onChange={change('password')} /><button disabled={busy} className="w-full rounded-xl bg-accent px-5 py-3 font-semibold text-white transition hover:brightness-105 disabled:opacity-60">{busy ? 'Signing in…' : 'Sign in'}</button></form>
  </AuthShell>
}

export function RegisterPage() {
  const { register } = useAuth(); const navigate = useNavigate()
  const [form, setForm] = useState({ full_name: '', email: '', password: '' }); const [error, setError] = useState(''); const [busy, setBusy] = useState(false)
  const change = (key) => (event) => setForm((current) => ({ ...current, [key]: event.target.value }))
  async function submit(event) { event.preventDefault(); setError(''); if (!form.full_name.trim()) { setError('Full name is required.'); return } if (!/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(form.email)) { setError('Enter a valid email address.'); return } if (form.password.length < 8) { setError('Password must be at least 8 characters.'); return } setBusy(true); try { await register(form.full_name, form.email, form.password); navigate('/dashboard', { replace: true }) } catch (failure) { setError(extractApiError(failure).message) } finally { setBusy(false) } }
  return <AuthShell title="Create your account" subtitle="Join a community that learns by sharing." footer={<>Already have an account? <Link className="font-semibold text-accent" to="/login">Sign in</Link></>}>
    {error && <p role="alert" className="mb-4 rounded-xl bg-rose-50 p-3 text-sm text-rose-700">{error}</p>}<form onSubmit={submit} noValidate><AuthField label="Full name" autoComplete="name" value={form.full_name} onChange={change('full_name')} /><AuthField label="Email" type="email" autoComplete="email" value={form.email} onChange={change('email')} /><AuthField label="Password" type="password" autoComplete="new-password" value={form.password} onChange={change('password')} /><p className="-mt-2 mb-4 text-xs text-slate-500">Use at least 8 characters.</p><button disabled={busy} className="w-full rounded-xl bg-accent px-5 py-3 font-semibold text-white transition hover:brightness-105 disabled:opacity-60">{busy ? 'Creating account…' : 'Create account'}</button></form>
  </AuthShell>
}
