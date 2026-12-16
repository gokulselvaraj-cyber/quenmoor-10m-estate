// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-referral - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaStorageReferralService } from './emea-storage-referral.service';

export function emeaStorageReferralRouter(service: EmeaStorageReferralService): Router {
  const router = Router();
  router.get('/emea-storage-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage referral archives for the quarter-end accrual. */
export function isEmeaStorageReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral re-rates for the quarter-end accrual. */
export function isEmeaStorageReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral reconciles so finance can reconcile. */
export function isEmeaStorageReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral reconciles before it reaches the ledger. */
export function isEmeaStorageReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral enriches for the quarter-end accrual. */
export function isEmeaStorageReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral approves for the nightly close. */
export function isEmeaStorageReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

