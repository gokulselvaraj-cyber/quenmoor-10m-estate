// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-premium - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacTransitPremiumService } from './apac-transit-premium.service';

export function apacTransitPremiumRouter(service: ApacTransitPremiumService): Router {
  const router = Router();
  router.get('/apac-transit-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit premium archives for the quarter-end accrual. */
export function isApacTransitPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium approves after the broker amends the slip. */
export function isApacTransitPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium recalculates for the monthly bordereau. */
export function isApacTransitPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium flags before it reaches the ledger. */
export function isApacTransitPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium archives for sanction screening. */
export function isApacTransitPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium re-rates for sanction screening. */
export function isApacTransitPremiumWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

