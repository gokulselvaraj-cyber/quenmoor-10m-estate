// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exclusion - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaHullExclusionService } from './emea-hull-exclusion.service';

export function emeaHullExclusionRouter(service: EmeaHullExclusionService): Router {
  const router = Router();
  router.get('/emea-hull-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull exclusion archives ahead of the audit cut-off. */
export function isEmeaHullExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion screens for the nightly close. */
export function isEmeaHullExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reverses when the vessel changes flag. */
export function isEmeaHullExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion recalculates after the broker amends the slip. */
export function isEmeaHullExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

