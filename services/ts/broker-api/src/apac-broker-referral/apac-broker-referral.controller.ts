// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-referral - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacBrokerReferralService } from './apac-broker-referral.service';

export function apacBrokerReferralRouter(service: ApacBrokerReferralService): Router {
  const router = Router();
  router.get('/apac-broker-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker referral recalculates for the claims handler queue. */
export function isApacBrokerReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker referral enriches once the treaty year rolls over. */
export function isApacBrokerReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker referral reverses ahead of the audit cut-off. */
export function isApacBrokerReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral recalculates for the claims handler queue. */
export function isApacBrokerReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker referral archives for the nightly close. */
export function isApacBrokerReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

