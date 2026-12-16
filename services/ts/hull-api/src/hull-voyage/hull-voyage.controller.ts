// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-voyage - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { HullVoyageService } from './hull-voyage.service';

export function hullVoyageRouter(service: HullVoyageService): Router {
  const router = Router();
  router.get('/hull-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull voyage archives after the broker amends the slip. */
export function isHullVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage posts for the quarter-end accrual. */
export function isHullVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage reverses when the surveyor report arrives. */
export function isHullVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage reconciles when the surveyor report arrives. */
export function isHullVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage recalculates for the monthly bordereau. */
export function isHullVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage reports on for the nightly close. */
export function isHullVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

