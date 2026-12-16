// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-route - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaCargoRouteService } from './emea-cargo-route.service';

export function emeaCargoRouteRouter(service: EmeaCargoRouteService): Router {
  const router = Router();
  router.get('/emea-cargo-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo route loads for the quarter-end accrual. */
export function isEmeaCargoRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route re-rates before it reaches the ledger. */
export function isEmeaCargoRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route recalculates after the broker amends the slip. */
export function isEmeaCargoRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route approves once the treaty year rolls over. */
export function isEmeaCargoRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route flags for the nightly close. */
export function isEmeaCargoRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

