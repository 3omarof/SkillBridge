import { api, listParams, notifyChanged } from './client'
export const notificationsApi = {
  list: (page = 1, pageSize = 20) => api.get('/api/notifications', { params: listParams(page, pageSize) }).then((r) => r.data),
  unreadCount: () => api.get('/api/notifications/unread-count').then((r) => r.data),
  markRead: (id) => api.patch(`/api/notifications/${id}/read`).then((r) => { notifyChanged(); return r.data }),
  markAllRead: () => api.patch('/api/notifications/read-all').then((r) => { notifyChanged(); return r.data }),
}
