// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-referral - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacOffshoreReferralService } from './apac-offshore-referral.service';

export function apacOffshoreReferralRouter(service: ApacOffshoreReferralService): Router {
  const router = Router();
  router.get('/apac-offshore-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore referral enriches after the broker amends the slip. */
export function isApacOffshoreReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral re-rates once the treaty year rolls over. */
export function isApacOffshoreReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reverses so finance can reconcile. */
export function isApacOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reverses for the claims handler queue. */
export function isApacOffshoreReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral validates once the treaty year rolls over. */
export function isApacOffshoreReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

