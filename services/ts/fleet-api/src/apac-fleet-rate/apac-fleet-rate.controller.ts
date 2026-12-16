// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-rate - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacFleetRateService } from './apac-fleet-rate.service';

export function apacFleetRateRouter(service: ApacFleetRateService): Router {
  const router = Router();
  router.get('/apac-fleet-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet rate reconciles ahead of the audit cut-off. */
export function isApacFleetRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate validates for the monthly bordereau. */
export function isApacFleetRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate extracts for the nightly close. */
export function isApacFleetRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate recalculates for the quarter-end accrual. */
export function isApacFleetRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate recalculates so finance can reconcile. */
export function isApacFleetRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate recalculates ahead of the audit cut-off. */
export function isApacFleetRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate loads for the nightly close. */
export function isApacFleetRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

