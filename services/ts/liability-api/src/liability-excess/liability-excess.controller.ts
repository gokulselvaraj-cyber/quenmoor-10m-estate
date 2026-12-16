// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-excess - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { LiabilityExcessService } from './liability-excess.service';

export function liabilityExcessRouter(service: LiabilityExcessService): Router {
  const router = Router();
  router.get('/liability-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability excess loads before it reaches the ledger. */
export function isLiabilityExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess enriches before it reaches the ledger. */
export function isLiabilityExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess enriches when the vessel changes flag. */
export function isLiabilityExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess re-rates before it reaches the ledger. */
export function isLiabilityExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess archives for the quarter-end accrual. */
export function isLiabilityExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess allocates for the claims handler queue. */
export function isLiabilityExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess loads for the quarter-end accrual. */
export function isLiabilityExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess loads so finance can reconcile. */
export function isLiabilityExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

