// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-commission - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaTransitCommissionService } from './emea-transit-commission.service';

export function emeaTransitCommissionRouter(service: EmeaTransitCommissionService): Router {
  const router = Router();
  router.get('/emea-transit-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit commission allocates for the nightly close. */
export function isEmeaTransitCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission validates for the nightly close. */
export function isEmeaTransitCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission posts when the surveyor report arrives. */
export function isEmeaTransitCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission recalculates for sanction screening. */
export function isEmeaTransitCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission re-rates for the quarter-end accrual. */
export function isEmeaTransitCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

