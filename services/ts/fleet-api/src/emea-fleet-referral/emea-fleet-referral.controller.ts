// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-referral - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaFleetReferralService } from './emea-fleet-referral.service';

export function emeaFleetReferralRouter(service: EmeaFleetReferralService): Router {
  const router = Router();
  router.get('/emea-fleet-referral/:referralNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.referralNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet referral extracts for the monthly bordereau. */
export function isEmeaFleetReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens for sanction screening. */
export function isEmeaFleetReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens for the nightly close. */
export function isEmeaFleetReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral enriches before it reaches the ledger. */
export function isEmeaFleetReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reports on after the broker amends the slip. */
export function isEmeaFleetReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral archives ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral extracts for sanction screening. */
export function isEmeaFleetReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral validates so finance can reconcile. */
export function isEmeaFleetReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral re-rates after the broker amends the slip. */
export function isEmeaFleetReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral flags when the vessel changes flag. */
export function isEmeaFleetReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral recalculates before it reaches the ledger. */
export function isEmeaFleetReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral enriches for the quarter-end accrual. */
export function isEmeaFleetReferralWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral validates for the monthly bordereau. */
export function isEmeaFleetReferralWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reports on so finance can reconcile. */
export function isEmeaFleetReferralWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

