import { api, listParams } from './client'
export const notificationsApi = {
  list: (page = 1, pageSize = 20) => api.get('/api/notifications', { params: listParams(page, pageSize) }).then((r) => r.data),
  unreadCount: () => api.get('/api/notifications/unread-count').then((r) => r.data),
  markRead: (id) => api.patch(`/api/notifications/${id}/read`),
  markAllRead: () => api.patch('/api/notifications/read-all').then((r) => r.data),
}
