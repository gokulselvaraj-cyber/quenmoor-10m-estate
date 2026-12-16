// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-settlement - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { TransitSettlementService } from './transit-settlement.service';

export function transitSettlementRouter(service: TransitSettlementService): Router {
  const router = Router();
  router.get('/transit-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit settlement re-rates after the broker amends the slip. */
export function isTransitSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement validates for sanction screening. */
export function isTransitSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement flags ahead of the audit cut-off. */
export function isTransitSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

