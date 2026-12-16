// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-route - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ReinsuranceRouteService } from './reinsurance-route.service';

export function reinsuranceRouteRouter(service: ReinsuranceRouteService): Router {
  const router = Router();
  router.get('/reinsurance-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance route flags when the surveyor report arrives. */
export function isReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route posts for sanction screening. */
export function isReinsuranceRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route flags when the vessel changes flag. */
export function isReinsuranceRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route reverses after the broker amends the slip. */
export function isReinsuranceRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

