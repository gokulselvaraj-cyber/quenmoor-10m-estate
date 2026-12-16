// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-depot - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaStorageDepotService } from './emea-storage-depot.service';

export function emeaStorageDepotRouter(service: EmeaStorageDepotService): Router {
  const router = Router();
  router.get('/emea-storage-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage depot flags so finance can reconcile. */
export function isEmeaStorageDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot flags for the nightly close. */
export function isEmeaStorageDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot screens so finance can reconcile. */
export function isEmeaStorageDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage depot screens so finance can reconcile. */
export function isEmeaStorageDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage depot re-rates for the quarter-end accrual. */
export function isEmeaStorageDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage depot recalculates once the treaty year rolls over. */
export function isEmeaStorageDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

