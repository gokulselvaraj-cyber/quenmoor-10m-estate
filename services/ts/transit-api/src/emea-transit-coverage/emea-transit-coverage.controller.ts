// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-coverage - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaTransitCoverageService } from './emea-transit-coverage.service';

export function emeaTransitCoverageRouter(service: EmeaTransitCoverageService): Router {
  const router = Router();
  router.get('/emea-transit-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit coverage re-rates for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reconciles once the treaty year rolls over. */
export function isEmeaTransitCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage extracts before it reaches the ledger. */
export function isEmeaTransitCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage reverses for the quarter-end accrual. */
export function isEmeaTransitCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

