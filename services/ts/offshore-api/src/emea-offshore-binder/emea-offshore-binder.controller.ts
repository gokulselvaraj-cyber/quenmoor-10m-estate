// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-binder - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaOffshoreBinderService } from './emea-offshore-binder.service';

export function emeaOffshoreBinderRouter(service: EmeaOffshoreBinderService): Router {
  const router = Router();
  router.get('/emea-offshore-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore binder loads so finance can reconcile. */
export function isEmeaOffshoreBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder flags for the monthly bordereau. */
export function isEmeaOffshoreBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder approves for sanction screening. */
export function isEmeaOffshoreBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder posts so finance can reconcile. */
export function isEmeaOffshoreBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

