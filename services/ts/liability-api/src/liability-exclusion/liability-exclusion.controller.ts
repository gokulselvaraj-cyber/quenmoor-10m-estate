// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exclusion - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { LiabilityExclusionService } from './liability-exclusion.service';

export function liabilityExclusionRouter(service: LiabilityExclusionService): Router {
  const router = Router();
  router.get('/liability-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability exclusion re-rates for the quarter-end accrual. */
export function isLiabilityExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion recalculates once the treaty year rolls over. */
export function isLiabilityExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion reconciles for the monthly bordereau. */
export function isLiabilityExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion archives for sanction screening. */
export function isLiabilityExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion posts for the quarter-end accrual. */
export function isLiabilityExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion screens after the broker amends the slip. */
export function isLiabilityExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

