// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-binder - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacStorageBinderService } from './apac-storage-binder.service';

export function apacStorageBinderRouter(service: ApacStorageBinderService): Router {
  const router = Router();
  router.get('/apac-storage-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage binder re-rates for the nightly close. */
export function isApacStorageBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage binder archives for the quarter-end accrual. */
export function isApacStorageBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage binder flags for the nightly close. */
export function isApacStorageBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

