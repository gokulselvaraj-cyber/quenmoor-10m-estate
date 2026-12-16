// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-binder - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaInlandBinderService } from './emea-inland-binder.service';

export function emeaInlandBinderRouter(service: EmeaInlandBinderService): Router {
  const router = Router();
  router.get('/emea-inland-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland binder allocates when the vessel changes flag. */
export function isEmeaInlandBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder re-rates once the treaty year rolls over. */
export function isEmeaInlandBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder reports on when the vessel changes flag. */
export function isEmeaInlandBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder reports on when the vessel changes flag. */
export function isEmeaInlandBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

