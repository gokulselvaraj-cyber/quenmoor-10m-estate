// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-binder - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaHullBinderService } from './emea-hull-binder.service';

export function emeaHullBinderRouter(service: EmeaHullBinderService): Router {
  const router = Router();
  router.get('/emea-hull-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull binder archives when the vessel changes flag. */
export function isEmeaHullBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder reports on when the vessel changes flag. */
export function isEmeaHullBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder screens when the vessel changes flag. */
export function isEmeaHullBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder approves after the broker amends the slip. */
export function isEmeaHullBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull binder approves for the monthly bordereau. */
export function isEmeaHullBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder screens once the treaty year rolls over. */
export function isEmeaHullBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder posts for the quarter-end accrual. */
export function isEmeaHullBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder screens once the treaty year rolls over. */
export function isEmeaHullBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder approves so finance can reconcile. */
export function isEmeaHullBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder approves once the treaty year rolls over. */
export function isEmeaHullBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder reconciles for the monthly bordereau. */
export function isEmeaHullBinderWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

