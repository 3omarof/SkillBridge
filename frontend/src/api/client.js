import axios from 'axios'

export const API_URL = (import.meta.env.VITE_API_URL || 'http://localhost:8080').replace(/\/$/, '')
export const SESSION_EVENT = 'skillbridge:session'
export const NOTIFICATIONS_EVENT = 'skillbridge:notifications-changed'
export const notifyChanged = () => window.dispatchEvent(new Event(NOTIFICATIONS_EVENT))

export function setStoredSession(token, suspendedMessage = '') {
  if (token) localStorage.setItem('skillbridge.token', token)
  else localStorage.removeItem('skillbridge.token')
  window.dispatchEvent(new CustomEvent(SESSION_EVENT, { detail: { token, suspendedMessage } }))
}

export const api = axios.create({ baseURL: API_URL, headers: { Accept: 'application/json' } })

api.interceptors.request.use((config) => {
  const token = localStorage.getItem('skillbridge.token')
  if (token) config.headers.Authorization = `Bearer ${token}`
  return config
})

api.interceptors.response.use(
  (response) => response,
  (error) => {
    const code = error?.response?.data?.error?.code
    if (error?.response?.status === 401) setStoredSession(null)
    if (error?.response?.status === 403 && code === 'ACCOUNT_SUSPENDED') {
      const hadSession = Boolean(localStorage.getItem('skillbridge.token'))
      setStoredSession(null, hadSession ? 'Your account is suspended. Contact support for help.' : '')
    }
    return Promise.reject(error)
  },
)

export const avatarUrl = (path) => path ? `${API_URL}${path}` : ''
export const listParams = (page = 1, pageSize = 20) => ({ page, pageSize })
