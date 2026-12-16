// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-settlement - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaHullSettlementService } from './emea-hull-settlement.service';

export function emeaHullSettlementRouter(service: EmeaHullSettlementService): Router {
  const router = Router();
  router.get('/emea-hull-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull settlement approves so finance can reconcile. */
export function isEmeaHullSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull settlement re-rates so finance can reconcile. */
export function isEmeaHullSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull settlement allocates for the claims handler queue. */
export function isEmeaHullSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull settlement extracts so finance can reconcile. */
export function isEmeaHullSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

