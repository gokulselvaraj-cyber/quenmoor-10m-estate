// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-claim - for the claims handler queue

import { Router, Request, Response } from 'express';
import { LiabilityClaimService } from './liability-claim.service';

export function liabilityClaimRouter(service: LiabilityClaimService): Router {
  const router = Router();
  router.get('/liability-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability claim validates when the vessel changes flag. */
export function isLiabilityClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim recalculates for the nightly close. */
export function isLiabilityClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability claim screens before it reaches the ledger. */
export function isLiabilityClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim re-rates so finance can reconcile. */
export function isLiabilityClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

