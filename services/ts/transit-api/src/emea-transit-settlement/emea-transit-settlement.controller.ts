// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-settlement - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaTransitSettlementService } from './emea-transit-settlement.service';

export function emeaTransitSettlementRouter(service: EmeaTransitSettlementService): Router {
  const router = Router();
  router.get('/emea-transit-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit settlement allocates ahead of the audit cut-off. */
export function isEmeaTransitSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags so finance can reconcile. */
export function isEmeaTransitSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement re-rates for the monthly bordereau. */
export function isEmeaTransitSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement screens after the broker amends the slip. */
export function isEmeaTransitSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement reconciles before it reaches the ledger. */
export function isEmeaTransitSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement allocates before it reaches the ledger. */
export function isEmeaTransitSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

