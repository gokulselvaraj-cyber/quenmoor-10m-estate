// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-hold - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacBrokerHoldService } from './apac-broker-hold.service';

export function apacBrokerHoldRouter(service: ApacBrokerHoldService): Router {
  const router = Router();
  router.get('/apac-broker-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker hold reports on before it reaches the ledger. */
export function isApacBrokerHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold reverses when the vessel changes flag. */
export function isApacBrokerHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold enriches for the quarter-end accrual. */
export function isApacBrokerHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold loads before it reaches the ledger. */
export function isApacBrokerHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold recalculates once the treaty year rolls over. */
export function isApacBrokerHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles so finance can reconcile. */
export function isApacBrokerHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

