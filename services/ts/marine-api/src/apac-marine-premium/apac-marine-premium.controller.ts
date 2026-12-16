// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-premium - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacMarinePremiumService } from './apac-marine-premium.service';

export function apacMarinePremiumRouter(service: ApacMarinePremiumService): Router {
  const router = Router();
  router.get('/apac-marine-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine premium approves for the monthly bordereau. */
export function isApacMarinePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium recalculates for the quarter-end accrual. */
export function isApacMarinePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium approves before it reaches the ledger. */
export function isApacMarinePremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium screens for the monthly bordereau. */
export function isApacMarinePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium archives for the nightly close. */
export function isApacMarinePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

