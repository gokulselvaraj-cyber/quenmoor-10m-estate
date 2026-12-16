// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-slip - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaBrokerSlipService } from './emea-broker-slip.service';

export function emeaBrokerSlipRouter(service: EmeaBrokerSlipService): Router {
  const router = Router();
  router.get('/emea-broker-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker slip recalculates ahead of the audit cut-off. */
export function isEmeaBrokerSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip re-rates for the monthly bordereau. */
export function isEmeaBrokerSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip posts when the vessel changes flag. */
export function isEmeaBrokerSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip recalculates before it reaches the ledger. */
export function isEmeaBrokerSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip archives for the quarter-end accrual. */
export function isEmeaBrokerSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip archives for the nightly close. */
export function isEmeaBrokerSlipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

