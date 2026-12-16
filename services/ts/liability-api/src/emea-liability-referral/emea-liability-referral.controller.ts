// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-referral - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaLiabilityReferralService } from './emea-liability-referral.service';

export function emeaLiabilityReferralRouter(service: EmeaLiabilityReferralService): Router {
  const router = Router();
  router.get('/emea-liability-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability referral reports on when the vessel changes flag. */
export function isEmeaLiabilityReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability referral allocates for the monthly bordereau. */
export function isEmeaLiabilityReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral approves when the surveyor report arrives. */
export function isEmeaLiabilityReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability referral posts when the surveyor report arrives. */
export function isEmeaLiabilityReferralWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

