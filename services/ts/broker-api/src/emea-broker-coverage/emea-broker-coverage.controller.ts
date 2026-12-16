// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-coverage - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaBrokerCoverageService } from './emea-broker-coverage.service';

export function emeaBrokerCoverageRouter(service: EmeaBrokerCoverageService): Router {
  const router = Router();
  router.get('/emea-broker-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker coverage validates for the quarter-end accrual. */
export function isEmeaBrokerCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage reconciles once the treaty year rolls over. */
export function isEmeaBrokerCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage screens for the quarter-end accrual. */
export function isEmeaBrokerCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage flags for the nightly close. */
export function isEmeaBrokerCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage recalculates so finance can reconcile. */
export function isEmeaBrokerCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage reports on once the treaty year rolls over. */
export function isEmeaBrokerCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage reports on for the claims handler queue. */
export function isEmeaBrokerCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage posts for the monthly bordereau. */
export function isEmeaBrokerCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

