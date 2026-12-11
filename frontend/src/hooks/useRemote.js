import { useCallback, useEffect, useState } from 'react'
import { extractApiError } from '../api/errors'

export function useRemote(request) {
  const [data, setData] = useState(null)
  const [loading, setLoading] = useState(true)
  const [error, setError] = useState(null)
  const [revision, setRevision] = useState(0)
  const refresh = useCallback(() => setRevision((value) => value + 1), [])
  useEffect(() => {
    let active = true
    setLoading(true); setError(null)
    request().then((result) => { if (active) setData(result) }).catch((failure) => { if (active) setError(extractApiError(failure)) }).finally(() => { if (active) setLoading(false) })
    return () => { active = false }
  }, [request, revision])
  return { data, setData, loading, error, refresh }
}
