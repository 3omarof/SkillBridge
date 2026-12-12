import { useEffect, useState } from 'react'
import { Link, NavLink, Outlet, useNavigate } from 'react-router-dom'
import { notificationsApi } from '../api/notifications'
import { avatarUrl, NOTIFICATIONS_EVENT } from '../api/client'
import { useAuth } from '../context/AuthContext'
import { Avatar, Button } from './ui'

const links = [
  { to: '/dashboard', label: 'Overview' }, { to: '/users', label: 'Find people' },
  { to: '/exchanges', label: 'Exchanges' }, { to: '/sessions', label: 'Sessions' },
  { to: '/notifications', label: 'Notifications' }, { to: '/profile', label: 'My profile' },
]

function Navbar({ onMenu, menuOpen }) {
  const { currentUser, logout } = useAuth()
  const [unread, setUnread] = useState(0)
  const navigate = useNavigate()
  useEffect(() => {
    let live = true
    const refresh = () => notificationsApi.unreadCount().then(({ unreadCount }) => { if (live) setUnread(unreadCount) }).catch(() => {})
    refresh()
    const interval = window.setInterval(refresh, 30000)
    window.addEventListener(NOTIFICATIONS_EVENT, refresh)
    return () => { live = false; window.clearInterval(interval); window.removeEventListener(NOTIFICATIONS_EVENT, refresh) }
  }, [])
  function signOut() { logout(); navigate('/login') }
  return <header className="sticky top-0 z-20 flex h-16 items-center justify-between border-b border-slate-200 bg-white/95 px-4 backdrop-blur sm:px-6">
    <div className="flex items-center gap-3"><button aria-label={menuOpen ? 'Close navigation menu' : 'Open navigation menu'} aria-controls="sidebar-navigation" aria-expanded={menuOpen} className="rounded-lg p-2 text-navy hover:bg-slate-100 lg:hidden" onClick={onMenu}>☰</button><Link to="/dashboard" className="font-bold text-navy">SkillBridge</Link></div>
    <div className="flex items-center gap-3"><Link aria-label={`Notifications${unread ? `, ${unread} unread` : ''}`} to="/notifications" className="relative rounded-lg p-2 text-slate-600 hover:bg-slate-100"><svg aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.8" className="h-5 w-5"><path strokeLinecap="round" strokeLinejoin="round" d="M14.857 17.082a23.848 23.848 0 0 0 5.454-1.31A8.967 8.967 0 0 1 18 9.75V9A6 6 0 0 0 6 9v.75a8.967 8.967 0 0 1-2.312 6.022c1.733.64 3.56 1.085 5.455 1.31m5.714 0a24.255 24.255 0 0 1-5.714 0m5.714 0a3 3 0 1 1-5.714 0" /></svg>{unread > 0 && <span className="absolute -right-1 -top-1 grid h-5 min-w-5 place-items-center rounded-full bg-accent px-1 text-[10px] font-bold text-white">{unread > 99 ? '99+' : unread}</span>}</Link><div className="hidden items-center gap-2 sm:flex"><Avatar name={currentUser?.full_name} src={avatarUrl(currentUser?.profile_picture_path)} size="sm" /><span className="max-w-36 truncate text-sm font-semibold text-navy">{currentUser?.full_name}</span></div><Button variant="ghost" className="px-2 text-sm" onClick={signOut}>Sign out</Button></div>
  </header>
}

function Sidebar({ open, onNavigate }) {
  const { role } = useAuth()
  return <><button tabIndex={open ? 0 : -1} aria-label="Close navigation menu" className={`fixed inset-0 z-30 bg-navy/40 lg:hidden ${open ? '' : 'hidden'}`} onClick={onNavigate} /><aside id="sidebar-navigation" className={`fixed inset-y-0 left-0 z-40 w-64 border-r border-slate-200 bg-white p-4 transition-transform lg:static lg:z-auto lg:block lg:translate-x-0 ${open ? 'translate-x-0' : 'hidden -translate-x-full'}`}><div className="mb-8 hidden h-12 items-center px-3 font-bold text-navy lg:flex">SkillBridge</div><nav aria-label="Main navigation" className="space-y-1">{[...links, ...(role === 'admin' ? [{ to: '/admin', label: 'Admin console' }] : [])].map((item) => <NavLink key={item.to} to={item.to} onClick={onNavigate} className={({ isActive }) => `block rounded-xl px-3 py-2.5 text-sm font-medium ${isActive ? 'bg-accent-light text-accent' : 'text-slate-600 hover:bg-slate-50 hover:text-navy'}`}>{item.label}</NavLink>)}</nav></aside></>
}

export function AppLayout() {
  const [menuOpen, setMenuOpen] = useState(false)
  const close = () => setMenuOpen(false)
  return <div className="min-h-screen bg-slate-50"><a href="#main-content" className="sr-only z-50 rounded-lg bg-white p-3 text-accent focus:not-sr-only focus:fixed focus:left-3 focus:top-3">Skip to main content</a><Navbar onMenu={() => setMenuOpen((value) => !value)} menuOpen={menuOpen} /><div className="mx-auto flex min-h-[calc(100vh-4rem)] max-w-[1440px]"><Sidebar open={menuOpen} onNavigate={close} /><main id="main-content" tabIndex={-1} className="min-w-0 flex-1 p-4 sm:p-6 lg:p-8"><Outlet /></main></div></div>
}
