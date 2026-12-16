// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-vessel - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { MarineVesselService } from './marine-vessel.service';

export function marineVesselRouter(service: MarineVesselService): Router {
  const router = Router();
  router.get('/marine-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine vessel reconciles before it reaches the ledger. */
export function isMarineVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel validates for the monthly bordereau. */
export function isMarineVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel allocates for the claims handler queue. */
export function isMarineVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel screens so finance can reconcile. */
export function isMarineVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine vessel reverses for the quarter-end accrual. */
export function isMarineVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel re-rates for the claims handler queue. */
export function isMarineVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

