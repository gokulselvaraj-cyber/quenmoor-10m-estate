// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exclusion - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaMarineExclusionService } from './emea-marine-exclusion.service';

export function emeaMarineExclusionRouter(service: EmeaMarineExclusionService): Router {
  const router = Router();
  router.get('/emea-marine-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine exclusion extracts so finance can reconcile. */
export function isEmeaMarineExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion extracts for the claims handler queue. */
export function isEmeaMarineExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion posts when the surveyor report arrives. */
export function isEmeaMarineExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion loads after the broker amends the slip. */
export function isEmeaMarineExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion reverses when the vessel changes flag. */
export function isEmeaMarineExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

