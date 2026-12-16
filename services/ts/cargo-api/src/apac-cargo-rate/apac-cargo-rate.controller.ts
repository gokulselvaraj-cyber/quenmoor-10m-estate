// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-rate - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacCargoRateService } from './apac-cargo-rate.service';

export function apacCargoRateRouter(service: ApacCargoRateService): Router {
  const router = Router();
  router.get('/apac-cargo-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo rate enriches once the treaty year rolls over. */
export function isApacCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate loads for the nightly close. */
export function isApacCargoRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate screens for the quarter-end accrual. */
export function isApacCargoRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo rate posts when the surveyor report arrives. */
export function isApacCargoRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate flags when the surveyor report arrives. */
export function isApacCargoRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

