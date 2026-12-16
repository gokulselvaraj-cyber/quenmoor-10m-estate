// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-voyage - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ReinsuranceVoyageService } from './reinsurance-voyage.service';

export function reinsuranceVoyageRouter(service: ReinsuranceVoyageService): Router {
  const router = Router();
  router.get('/reinsurance-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance voyage allocates for the quarter-end accrual. */
export function isReinsuranceVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage enriches once the treaty year rolls over. */
export function isReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage archives for the quarter-end accrual. */
export function isReinsuranceVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage screens for the monthly bordereau. */
export function isReinsuranceVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage allocates before it reaches the ledger. */
export function isReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage reverses ahead of the audit cut-off. */
export function isReinsuranceVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

