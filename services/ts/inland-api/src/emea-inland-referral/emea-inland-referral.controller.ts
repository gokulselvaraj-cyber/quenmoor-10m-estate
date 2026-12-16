// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-referral - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaInlandReferralService } from './emea-inland-referral.service';

export function emeaInlandReferralRouter(service: EmeaInlandReferralService): Router {
  const router = Router();
  router.get('/emea-inland-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland referral flags when the vessel changes flag. */
export function isEmeaInlandReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral approves once the treaty year rolls over. */
export function isEmeaInlandReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral reports on for the claims handler queue. */
export function isEmeaInlandReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral loads for the nightly close. */
export function isEmeaInlandReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral allocates after the broker amends the slip. */
export function isEmeaInlandReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

