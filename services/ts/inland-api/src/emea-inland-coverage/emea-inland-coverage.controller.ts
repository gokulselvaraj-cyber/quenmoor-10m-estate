// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-coverage - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaInlandCoverageService } from './emea-inland-coverage.service';

export function emeaInlandCoverageRouter(service: EmeaInlandCoverageService): Router {
  const router = Router();
  router.get('/emea-inland-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland coverage reverses before it reaches the ledger. */
export function isEmeaInlandCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage re-rates before it reaches the ledger. */
export function isEmeaInlandCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage reverses after the broker amends the slip. */
export function isEmeaInlandCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage loads before it reaches the ledger. */
export function isEmeaInlandCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

