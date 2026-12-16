// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-currency - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaLiabilityCurrencyService } from './emea-liability-currency.service';

export function emeaLiabilityCurrencyRouter(service: EmeaLiabilityCurrencyService): Router {
  const router = Router();
  router.get('/emea-liability-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability currency reverses for the nightly close. */
export function isEmeaLiabilityCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency recalculates when the vessel changes flag. */
export function isEmeaLiabilityCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency validates so finance can reconcile. */
export function isEmeaLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability currency recalculates for sanction screening. */
export function isEmeaLiabilityCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability currency reports on for the monthly bordereau. */
export function isEmeaLiabilityCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability currency reconciles when the surveyor report arrives. */
export function isEmeaLiabilityCurrencyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

