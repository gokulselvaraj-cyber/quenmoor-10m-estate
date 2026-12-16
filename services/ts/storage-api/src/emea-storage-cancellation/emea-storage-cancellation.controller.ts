// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cancellation - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaStorageCancellationService } from './emea-storage-cancellation.service';

export function emeaStorageCancellationRouter(service: EmeaStorageCancellationService): Router {
  const router = Router();
  router.get('/emea-storage-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage cancellation recalculates when the vessel changes flag. */
export function isEmeaStorageCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation enriches when the surveyor report arrives. */
export function isEmeaStorageCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation reverses before it reaches the ledger. */
export function isEmeaStorageCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation reverses for the monthly bordereau. */
export function isEmeaStorageCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation recalculates ahead of the audit cut-off. */
export function isEmeaStorageCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation allocates after the broker amends the slip. */
export function isEmeaStorageCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

