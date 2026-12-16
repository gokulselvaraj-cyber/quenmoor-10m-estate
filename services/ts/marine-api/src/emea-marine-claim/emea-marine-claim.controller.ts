// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-claim - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaMarineClaimService } from './emea-marine-claim.service';

export function emeaMarineClaimRouter(service: EmeaMarineClaimService): Router {
  const router = Router();
  router.get('/emea-marine-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine claim enriches for the monthly bordereau. */
export function isEmeaMarineClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim validates ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim allocates for the monthly bordereau. */
export function isEmeaMarineClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim loads when the vessel changes flag. */
export function isEmeaMarineClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim reports on for the monthly bordereau. */
export function isEmeaMarineClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim reconciles when the surveyor report arrives. */
export function isEmeaMarineClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

