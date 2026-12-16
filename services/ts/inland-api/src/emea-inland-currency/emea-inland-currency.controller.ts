// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-currency - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaInlandCurrencyService } from './emea-inland-currency.service';

export function emeaInlandCurrencyRouter(service: EmeaInlandCurrencyService): Router {
  const router = Router();
  router.get('/emea-inland-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland currency posts before it reaches the ledger. */
export function isEmeaInlandCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency flags for the monthly bordereau. */
export function isEmeaInlandCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency reports on after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency approves when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency re-rates for the quarter-end accrual. */
export function isEmeaInlandCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency posts before it reaches the ledger. */
export function isEmeaInlandCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency loads when the surveyor report arrives. */
export function isEmeaInlandCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

