// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-coverage - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { OffshoreCoverageService } from './offshore-coverage.service';

export function offshoreCoverageRouter(service: OffshoreCoverageService): Router {
  const router = Router();
  router.get('/offshore-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore coverage re-rates for sanction screening. */
export function isOffshoreCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage approves before it reaches the ledger. */
export function isOffshoreCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage re-rates when the surveyor report arrives. */
export function isOffshoreCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

