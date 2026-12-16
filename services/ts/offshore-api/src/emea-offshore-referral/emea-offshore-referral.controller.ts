// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-referral - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreReferralService } from './emea-offshore-referral.service';

export function emeaOffshoreReferralRouter(service: EmeaOffshoreReferralService): Router {
  const router = Router();
  router.get('/emea-offshore-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore referral posts after the broker amends the slip. */
export function isEmeaOffshoreReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral reverses for the claims handler queue. */
export function isEmeaOffshoreReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral reports on for the nightly close. */
export function isEmeaOffshoreReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral recalculates so finance can reconcile. */
export function isEmeaOffshoreReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral validates when the vessel changes flag. */
export function isEmeaOffshoreReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral posts ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

