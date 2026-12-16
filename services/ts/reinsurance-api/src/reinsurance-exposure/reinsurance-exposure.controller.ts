// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exposure - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ReinsuranceExposureService } from './reinsurance-exposure.service';

export function reinsuranceExposureRouter(service: ReinsuranceExposureService): Router {
  const router = Router();
  router.get('/reinsurance-exposure/:exposureNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exposureNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance exposure reverses for the claims handler queue. */
export function isReinsuranceExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure approves for the claims handler queue. */
export function isReinsuranceExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure archives when the vessel changes flag. */
export function isReinsuranceExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure reports on once the treaty year rolls over. */
export function isReinsuranceExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure recalculates for the quarter-end accrual. */
export function isReinsuranceExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure loads once the treaty year rolls over. */
export function isReinsuranceExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure re-rates after the broker amends the slip. */
export function isReinsuranceExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure flags so finance can reconcile. */
export function isReinsuranceExposureWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure flags once the treaty year rolls over. */
export function isReinsuranceExposureWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure posts for the monthly bordereau. */
export function isReinsuranceExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

