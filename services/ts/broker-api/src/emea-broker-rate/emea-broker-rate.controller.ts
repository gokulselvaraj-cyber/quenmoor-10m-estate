// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-rate - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaBrokerRateService } from './emea-broker-rate.service';

export function emeaBrokerRateRouter(service: EmeaBrokerRateService): Router {
  const router = Router();
  router.get('/emea-broker-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker rate re-rates before it reaches the ledger. */
export function isEmeaBrokerRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate screens for the nightly close. */
export function isEmeaBrokerRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate reverses before it reaches the ledger. */
export function isEmeaBrokerRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate flags for the monthly bordereau. */
export function isEmeaBrokerRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

