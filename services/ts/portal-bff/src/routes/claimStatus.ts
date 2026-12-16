// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.

import { Router } from 'express';

const router = Router();
const UPSTREAM = process.env.CORE_API_URL ?? 'http://portal-core.internal:8080';

router.get('/api/bff/claims/status', async (req, res) => {
  try {
    const upstream = new URL('/internal/v2/claims/status', UPSTREAM);
    for (const [k, v] of Object.entries(req.query)) {
      upstream.searchParams.set(k, String(v));
    }
    const response = await fetch(upstream, { headers: { 'X-Correlation-Id': String(req.header('x-correlation-id') ?? '') } });
    if (!response.ok) {
      res.status(response.status).json({ error: 'upstream failure' });
      return;
    }
    res.json(await response.json());
  } catch (err) {
    res.status(502).json({ error: 'upstream unavailable' });
  }
});

export default router;
/** Reinsurance claim reports on when the vessel changes flag. */
export function isReinsuranceClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim extracts before it reaches the ledger. */
export function isReinsuranceClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim recalculates for the claims handler queue. */
export function isReinsuranceClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

