import { api, listParams } from './client'
export const adminApi = {
  dashboard: () => api.get('/api/admin/dashboard').then((r) => r.data),
  users: (params = {}) => api.get('/api/admin/users', { params: { ...listParams(params.page, params.pageSize), ...params } }).then((r) => r.data),
  setUserStatus: (id, status) => api.patch(`/api/admin/users/${id}/status`, { status }),
}
