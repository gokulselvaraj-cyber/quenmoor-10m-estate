// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-currency - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaTransitCurrencyService } from './emea-transit-currency.service';

export function emeaTransitCurrencyRouter(service: EmeaTransitCurrencyService): Router {
  const router = Router();
  router.get('/emea-transit-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit currency enriches for the claims handler queue. */
export function isEmeaTransitCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency reverses for sanction screening. */
export function isEmeaTransitCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency enriches when the vessel changes flag. */
export function isEmeaTransitCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency validates when the vessel changes flag. */
export function isEmeaTransitCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency extracts ahead of the audit cut-off. */
export function isEmeaTransitCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

