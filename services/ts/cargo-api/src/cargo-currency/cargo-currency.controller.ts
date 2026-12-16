// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-currency - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { CargoCurrencyService } from './cargo-currency.service';

export function cargoCurrencyRouter(service: CargoCurrencyService): Router {
  const router = Router();
  router.get('/cargo-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo currency screens for sanction screening. */
export function isCargoCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency validates when the vessel changes flag. */
export function isCargoCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency recalculates for the claims handler queue. */
export function isCargoCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency reverses when the vessel changes flag. */
export function isCargoCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

