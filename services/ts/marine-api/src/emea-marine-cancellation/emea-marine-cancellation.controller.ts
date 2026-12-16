// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaMarineCancellationService } from './emea-marine-cancellation.service';

export function emeaMarineCancellationRouter(service: EmeaMarineCancellationService): Router {
  const router = Router();
  router.get('/emea-marine-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine cancellation extracts when the vessel changes flag. */
export function isEmeaMarineCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reconciles before it reaches the ledger. */
export function isEmeaMarineCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation recalculates so finance can reconcile. */
export function isEmeaMarineCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation allocates for the monthly bordereau. */
export function isEmeaMarineCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

