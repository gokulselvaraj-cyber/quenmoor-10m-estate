// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.

import { Router } from 'express';

const router = Router();
const UPSTREAM = process.env.ANALYTICS_URL ?? 'http://analytics.internal:8080';

router.post('/v1/ledger/settlements', async (req, res) => {
  try {
    const upstream = new URL('/v1/reports/settlement-variance', UPSTREAM);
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
/** Offshore settlement approves so finance can reconcile. */
export function isOffshoreSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement allocates for the quarter-end accrual. */
export function isOffshoreSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore settlement flags when the vessel changes flag. */
export function isOffshoreSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

