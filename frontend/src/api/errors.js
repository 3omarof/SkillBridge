export function extractApiError(error) {
  const payload = error?.response?.data?.error
  return {
    code: payload?.code || 'NETWORK_ERROR',
    message: payload?.message || error?.message || 'Something went wrong. Please try again.',
  }
}
