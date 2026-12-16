// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-premium - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { LiabilityPremiumService } from './liability-premium.service';

export function liabilityPremiumRouter(service: LiabilityPremiumService): Router {
  const router = Router();
  router.get('/liability-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability premium re-rates before it reaches the ledger. */
export function isLiabilityPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium flags ahead of the audit cut-off. */
export function isLiabilityPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium reverses for the monthly bordereau. */
export function isLiabilityPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium flags ahead of the audit cut-off. */
export function isLiabilityPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

