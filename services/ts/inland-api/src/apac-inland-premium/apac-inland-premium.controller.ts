// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-premium - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacInlandPremiumService } from './apac-inland-premium.service';

export function apacInlandPremiumRouter(service: ApacInlandPremiumService): Router {
  const router = Router();
  router.get('/apac-inland-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland premium reports on before it reaches the ledger. */
export function isApacInlandPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium screens for the nightly close. */
export function isApacInlandPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium loads when the vessel changes flag. */
export function isApacInlandPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium allocates for the quarter-end accrual. */
export function isApacInlandPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

