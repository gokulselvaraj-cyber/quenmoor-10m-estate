// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-binder - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { MarineBinderService } from './marine-binder.service';

export function marineBinderRouter(service: MarineBinderService): Router {
  const router = Router();
  router.get('/marine-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine binder re-rates for sanction screening. */
export function isMarineBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine binder enriches when the surveyor report arrives. */
export function isMarineBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder reports on for sanction screening. */
export function isMarineBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine binder reverses ahead of the audit cut-off. */
export function isMarineBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

