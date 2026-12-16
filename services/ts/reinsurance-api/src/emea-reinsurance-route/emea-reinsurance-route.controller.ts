// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-route - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceRouteService } from './emea-reinsurance-route.service';

export function emeaReinsuranceRouteRouter(service: EmeaReinsuranceRouteService): Router {
  const router = Router();
  router.get('/emea-reinsurance-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance route allocates before it reaches the ledger. */
export function isEmeaReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route reverses for the quarter-end accrual. */
export function isEmeaReinsuranceRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route validates after the broker amends the slip. */
export function isEmeaReinsuranceRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route allocates for the claims handler queue. */
export function isEmeaReinsuranceRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

