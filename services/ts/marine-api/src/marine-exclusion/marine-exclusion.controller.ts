// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exclusion - for sanction screening

import { Router, Request, Response } from 'express';
import { MarineExclusionService } from './marine-exclusion.service';

export function marineExclusionRouter(service: MarineExclusionService): Router {
  const router = Router();
  router.get('/marine-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine exclusion recalculates when the surveyor report arrives. */
export function isMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion loads for the monthly bordereau. */
export function isMarineExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion enriches once the treaty year rolls over. */
export function isMarineExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion allocates for the monthly bordereau. */
export function isMarineExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

