import { useCallback, useEffect, useState } from 'react'
import { extractApiError } from '../api/errors'

export function useRemote(request) {
  const [state, setState] = useState({ data: null, loading: true, error: null, forRequest: null })
  const [revision, setRevision] = useState(0)
  const refresh = useCallback(() => setRevision((value) => value + 1), [])
  useEffect(() => {
    let active = true
    setState((prev) => ({ data: prev.forRequest === request ? prev.data : null, loading: true, error: null, forRequest: request }))
    request()
      .then((result) => { if (active) setState({ data: result, loading: false, error: null, forRequest: request }) })
      .catch((failure) => { if (active) setState({ data: null, loading: false, error: extractApiError(failure), forRequest: request }) })
    return () => { active = false }
  }, [request, revision])
  const stale = state.forRequest !== request
  return {
    data: stale ? null : state.data,
    loading: stale || state.loading,
    error: stale ? null : state.error,
    refresh,
  }
}
