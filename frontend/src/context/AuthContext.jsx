import { createContext, useCallback, useContext, useEffect, useMemo, useState } from 'react'
import { authApi } from '../api/auth'
import { SESSION_EVENT, setStoredSession } from '../api/client'
import { usersApi } from '../api/users'

const AuthContext = createContext(null)

export function AuthProvider({ children }) {
  const [token, setToken] = useState(() => localStorage.getItem('skillbridge.token'))
  const [currentUser, setCurrentUser] = useState(null)
  const [loading, setLoading] = useState(true)
  const [authNotice, setAuthNotice] = useState('')
  const logout = useCallback(() => { setStoredSession(null); setCurrentUser(null); setAuthNotice('') }, [])
  const acceptSession = useCallback((result) => { setStoredSession(result.token); setToken(result.token); setCurrentUser(result.user); setAuthNotice('') }, [])
  const refreshUser = useCallback(async () => {
    if (!localStorage.getItem('skillbridge.token')) return null
    const user = await usersApi.me()
    setCurrentUser(user)
    return user
  }, [])
  const login = useCallback(async (email, password) => { const result = await authApi.login({ email, password }); acceptSession(result); return result.user }, [acceptSession])
  const register = useCallback(async (full_name, email, password) => { const result = await authApi.register({ full_name, email, password }); acceptSession(result); return result.user }, [acceptSession])

  useEffect(() => {
    const sync = (event) => { setToken(event.detail?.token || null); setCurrentUser(null); if (event.detail?.suspendedMessage) setAuthNotice(event.detail.suspendedMessage) }
    window.addEventListener(SESSION_EVENT, sync)
    return () => window.removeEventListener(SESSION_EVENT, sync)
  }, [])
  useEffect(() => {
    let active = true
    if (!token) { setLoading(false); setCurrentUser(null); return () => { active = false } }
    setLoading(true)
    usersApi.me().then((user) => { if (active) setCurrentUser(user) }).catch(() => { if (active) setCurrentUser(null) }).finally(() => { if (active) setLoading(false) })
    return () => { active = false }
  }, [token])
  const value = useMemo(() => ({ token, currentUser, role: currentUser?.role || null, loading, authNotice, login, logout, register, refreshUser, clearAuthNotice: () => setAuthNotice('') }), [token, currentUser, loading, authNotice, login, logout, register, refreshUser])
  return <AuthContext.Provider value={value}>{children}</AuthContext.Provider>
}

export function useAuth() {
  const context = useContext(AuthContext)
  if (!context) throw new Error('useAuth must be used inside AuthProvider')
  return context
}
