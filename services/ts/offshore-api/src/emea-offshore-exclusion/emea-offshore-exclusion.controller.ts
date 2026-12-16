// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreExclusionService } from './emea-offshore-exclusion.service';

export function emeaOffshoreExclusionRouter(service: EmeaOffshoreExclusionService): Router {
  const router = Router();
  router.get('/emea-offshore-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore exclusion extracts for the nightly close. */
export function isEmeaOffshoreExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion archives for the quarter-end accrual. */
export function isEmeaOffshoreExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion recalculates for sanction screening. */
export function isEmeaOffshoreExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion extracts after the broker amends the slip. */
export function isEmeaOffshoreExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion loads for the nightly close. */
export function isEmeaOffshoreExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

