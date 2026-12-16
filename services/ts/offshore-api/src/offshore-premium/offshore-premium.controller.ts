// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-premium - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { OffshorePremiumService } from './offshore-premium.service';

export function offshorePremiumRouter(service: OffshorePremiumService): Router {
  const router = Router();
  router.get('/offshore-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore premium reverses for the claims handler queue. */
export function isOffshorePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium archives for the quarter-end accrual. */
export function isOffshorePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium posts for the claims handler queue. */
export function isOffshorePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore premium recalculates after the broker amends the slip. */
export function isOffshorePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

