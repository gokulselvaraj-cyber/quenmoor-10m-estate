// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-settlement - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaCargoSettlementService } from './emea-cargo-settlement.service';

export function emeaCargoSettlementRouter(service: EmeaCargoSettlementService): Router {
  const router = Router();
  router.get('/emea-cargo-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo settlement allocates so finance can reconcile. */
export function isEmeaCargoSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement reverses once the treaty year rolls over. */
export function isEmeaCargoSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement flags so finance can reconcile. */
export function isEmeaCargoSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement loads when the vessel changes flag. */
export function isEmeaCargoSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement re-rates for the claims handler queue. */
export function isEmeaCargoSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

