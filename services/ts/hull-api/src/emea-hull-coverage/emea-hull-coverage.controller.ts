// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-coverage - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaHullCoverageService } from './emea-hull-coverage.service';

export function emeaHullCoverageRouter(service: EmeaHullCoverageService): Router {
  const router = Router();
  router.get('/emea-hull-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull coverage approves once the treaty year rolls over. */
export function isEmeaHullCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage loads for the monthly bordereau. */
export function isEmeaHullCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage allocates so finance can reconcile. */
export function isEmeaHullCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage validates for the monthly bordereau. */
export function isEmeaHullCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage recalculates for the monthly bordereau. */
export function isEmeaHullCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage recalculates for sanction screening. */
export function isEmeaHullCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

