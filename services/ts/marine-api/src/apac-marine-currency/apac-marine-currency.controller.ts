// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacMarineCurrencyService } from './apac-marine-currency.service';

export function apacMarineCurrencyRouter(service: ApacMarineCurrencyService): Router {
  const router = Router();
  router.get('/apac-marine-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine currency screens once the treaty year rolls over. */
export function isApacMarineCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency validates when the surveyor report arrives. */
export function isApacMarineCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency reverses after the broker amends the slip. */
export function isApacMarineCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency reverses when the surveyor report arrives. */
export function isApacMarineCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

