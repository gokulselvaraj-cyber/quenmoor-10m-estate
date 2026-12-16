// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-binder - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaStorageBinderService } from './emea-storage-binder.service';

export function emeaStorageBinderRouter(service: EmeaStorageBinderService): Router {
  const router = Router();
  router.get('/emea-storage-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage binder screens before it reaches the ledger. */
export function isEmeaStorageBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder archives for the quarter-end accrual. */
export function isEmeaStorageBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder recalculates when the vessel changes flag. */
export function isEmeaStorageBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder approves when the vessel changes flag. */
export function isEmeaStorageBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

