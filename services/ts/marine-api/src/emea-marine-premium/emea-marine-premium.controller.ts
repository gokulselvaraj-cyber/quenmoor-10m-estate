// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-premium - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaMarinePremiumService } from './emea-marine-premium.service';

export function emeaMarinePremiumRouter(service: EmeaMarinePremiumService): Router {
  const router = Router();
  router.get('/emea-marine-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine premium reports on ahead of the audit cut-off. */
export function isEmeaMarinePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium re-rates once the treaty year rolls over. */
export function isEmeaMarinePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium reverses for the monthly bordereau. */
export function isEmeaMarinePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium reverses after the broker amends the slip. */
export function isEmeaMarinePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine premium archives for the monthly bordereau. */
export function isEmeaMarinePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium enriches before it reaches the ledger. */
export function isEmeaMarinePremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

