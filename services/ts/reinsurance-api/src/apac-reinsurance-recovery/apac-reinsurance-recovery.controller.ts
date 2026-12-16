// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-recovery - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacReinsuranceRecoveryService } from './apac-reinsurance-recovery.service';

export function apacReinsuranceRecoveryRouter(service: ApacReinsuranceRecoveryService): Router {
  const router = Router();
  router.get('/apac-reinsurance-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance recovery loads once the treaty year rolls over. */
export function isApacReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery flags when the vessel changes flag. */
export function isApacReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery flags for the quarter-end accrual. */
export function isApacReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reconciles for sanction screening. */
export function isApacReinsuranceRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery extracts for the claims handler queue. */
export function isApacReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery approves for the nightly close. */
export function isApacReinsuranceRecoveryWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

