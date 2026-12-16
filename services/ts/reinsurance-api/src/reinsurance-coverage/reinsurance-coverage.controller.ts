// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-coverage - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ReinsuranceCoverageService } from './reinsurance-coverage.service';

export function reinsuranceCoverageRouter(service: ReinsuranceCoverageService): Router {
  const router = Router();
  router.get('/reinsurance-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance coverage archives for sanction screening. */
export function isReinsuranceCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage extracts for the claims handler queue. */
export function isReinsuranceCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage extracts ahead of the audit cut-off. */
export function isReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage recalculates once the treaty year rolls over. */
export function isReinsuranceCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage re-rates when the vessel changes flag. */
export function isReinsuranceCoverageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage loads for the quarter-end accrual. */
export function isReinsuranceCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

