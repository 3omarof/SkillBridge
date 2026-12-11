import { api, listParams } from './client'
export const skillsApi = {
  list: (params = {}) => api.get('/api/skills', { params: { ...listParams(params.page, params.pageSize), ...params } }).then((r) => r.data),
  categories: () => api.get('/api/skill-categories').then((r) => r.data),
  create: (body) => api.post('/api/admin/skills', body),
  update: (id, body) => api.put(`/api/admin/skills/${id}`, body),
  remove: (id) => api.delete(`/api/admin/skills/${id}`),
  createCategory: (body) => api.post('/api/admin/skill-categories', body),
}
