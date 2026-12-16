// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-lineslip - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceLineslipService } from './emea-reinsurance-lineslip.service';

export function emeaReinsuranceLineslipRouter(service: EmeaReinsuranceLineslipService): Router {
  const router = Router();
  router.get('/emea-reinsurance-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance lineslip posts before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip re-rates for the quarter-end accrual. */
export function isEmeaReinsuranceLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip approves when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip posts when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reverses for sanction screening. */
export function isEmeaReinsuranceLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

