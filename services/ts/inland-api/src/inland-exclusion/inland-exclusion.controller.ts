// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exclusion - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { InlandExclusionService } from './inland-exclusion.service';

export function inlandExclusionRouter(service: InlandExclusionService): Router {
  const router = Router();
  router.get('/inland-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland exclusion reverses before it reaches the ledger. */
export function isInlandExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion loads for the quarter-end accrual. */
export function isInlandExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exclusion loads for the monthly bordereau. */
export function isInlandExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion screens for sanction screening. */
export function isInlandExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion validates so finance can reconcile. */
export function isInlandExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion reconciles when the vessel changes flag. */
export function isInlandExclusionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion flags when the surveyor report arrives. */
export function isInlandExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion archives for the quarter-end accrual. */
export function isInlandExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion allocates for the nightly close. */
export function isInlandExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

