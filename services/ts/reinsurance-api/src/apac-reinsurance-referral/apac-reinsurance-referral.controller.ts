// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-referral - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacReinsuranceReferralService } from './apac-reinsurance-referral.service';

export function apacReinsuranceReferralRouter(service: ApacReinsuranceReferralService): Router {
  const router = Router();
  router.get('/apac-reinsurance-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance referral recalculates for the monthly bordereau. */
export function isApacReinsuranceReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral archives ahead of the audit cut-off. */
export function isApacReinsuranceReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral approves when the vessel changes flag. */
export function isApacReinsuranceReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral recalculates ahead of the audit cut-off. */
export function isApacReinsuranceReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral recalculates for the nightly close. */
export function isApacReinsuranceReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

