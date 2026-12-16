// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaProjectExclusionService } from './emea-project-exclusion.service';

export function emeaProjectExclusionRouter(service: EmeaProjectExclusionService): Router {
  const router = Router();
  router.get('/emea-project-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project exclusion approves for the quarter-end accrual. */
export function isEmeaProjectExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion archives for the claims handler queue. */
export function isEmeaProjectExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion loads for the monthly bordereau. */
export function isEmeaProjectExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

