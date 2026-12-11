import { api, listParams } from './client'
export const usersApi = {
  me: () => api.get('/api/users/me').then((r) => r.data),
  updateMe: (body) => api.put('/api/users/me', body).then((r) => r.data),
  uploadAvatar: (file) => { const data = new FormData(); data.append('file', file); return api.post('/api/users/me/avatar', data).then((r) => r.data) },
  browse: (params = {}) => api.get('/api/users', { params: { ...listParams(params.page, params.pageSize), ...params } }).then((r) => r.data),
  get: (id) => api.get(`/api/users/${id}`).then((r) => r.data),
  reviews: (id) => api.get(`/api/users/${id}/reviews`).then((r) => r.data),
  skills: () => api.get('/api/users/me/skills').then((r) => r.data),
  addOffered: (body) => api.post('/api/users/me/offered-skills', body),
  removeOffered: (id) => api.delete(`/api/users/me/offered-skills/${id}`),
  addWanted: (body) => api.post('/api/users/me/wanted-skills', body),
  removeWanted: (id) => api.delete(`/api/users/me/wanted-skills/${id}`),
}
