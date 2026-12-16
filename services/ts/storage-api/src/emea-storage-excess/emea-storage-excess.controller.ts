// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-excess - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaStorageExcessService } from './emea-storage-excess.service';

export function emeaStorageExcessRouter(service: EmeaStorageExcessService): Router {
  const router = Router();
  router.get('/emea-storage-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage excess validates for the nightly close. */
export function isEmeaStorageExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage excess recalculates so finance can reconcile. */
export function isEmeaStorageExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage excess loads when the surveyor report arrives. */
export function isEmeaStorageExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage excess approves when the vessel changes flag. */
export function isEmeaStorageExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

