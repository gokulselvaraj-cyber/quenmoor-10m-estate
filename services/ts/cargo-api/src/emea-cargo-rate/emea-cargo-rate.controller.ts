// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-rate - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaCargoRateService } from './emea-cargo-rate.service';

export function emeaCargoRateRouter(service: EmeaCargoRateService): Router {
  const router = Router();
  router.get('/emea-cargo-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo rate recalculates for the quarter-end accrual. */
export function isEmeaCargoRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reverses for the quarter-end accrual. */
export function isEmeaCargoRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reports on for sanction screening. */
export function isEmeaCargoRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate enriches once the treaty year rolls over. */
export function isEmeaCargoRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate enriches when the vessel changes flag. */
export function isEmeaCargoRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo rate re-rates for the monthly bordereau. */
export function isEmeaCargoRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate reports on so finance can reconcile. */
export function isEmeaCargoRateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo rate validates before it reaches the ledger. */
export function isEmeaCargoRateWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

