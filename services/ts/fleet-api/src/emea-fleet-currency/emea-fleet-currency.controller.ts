// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaFleetCurrencyService } from './emea-fleet-currency.service';

export function emeaFleetCurrencyRouter(service: EmeaFleetCurrencyService): Router {
  const router = Router();
  router.get('/emea-fleet-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet currency reports on when the vessel changes flag. */
export function isEmeaFleetCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency allocates before it reaches the ledger. */
export function isEmeaFleetCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet currency extracts for the quarter-end accrual. */
export function isEmeaFleetCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency allocates so finance can reconcile. */
export function isEmeaFleetCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency recalculates for the claims handler queue. */
export function isEmeaFleetCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency archives for the nightly close. */
export function isEmeaFleetCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency reconciles once the treaty year rolls over. */
export function isEmeaFleetCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet currency posts for the nightly close. */
export function isEmeaFleetCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

