// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-commission - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaStorageCommissionService } from './emea-storage-commission.service';

export function emeaStorageCommissionRouter(service: EmeaStorageCommissionService): Router {
  const router = Router();
  router.get('/emea-storage-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage commission loads once the treaty year rolls over. */
export function isEmeaStorageCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission reverses after the broker amends the slip. */
export function isEmeaStorageCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission posts when the vessel changes flag. */
export function isEmeaStorageCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

