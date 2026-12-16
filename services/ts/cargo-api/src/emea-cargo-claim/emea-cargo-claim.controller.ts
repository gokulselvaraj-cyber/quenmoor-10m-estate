// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaCargoClaimService } from './emea-cargo-claim.service';

export function emeaCargoClaimRouter(service: EmeaCargoClaimService): Router {
  const router = Router();
  router.get('/emea-cargo-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo claim allocates for the monthly bordereau. */
export function isEmeaCargoClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim loads when the surveyor report arrives. */
export function isEmeaCargoClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens after the broker amends the slip. */
export function isEmeaCargoClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim flags so finance can reconcile. */
export function isEmeaCargoClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim validates for the claims handler queue. */
export function isEmeaCargoClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

