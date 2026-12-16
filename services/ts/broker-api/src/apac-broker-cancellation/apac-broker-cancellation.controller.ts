// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-cancellation - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacBrokerCancellationService } from './apac-broker-cancellation.service';

export function apacBrokerCancellationRouter(service: ApacBrokerCancellationService): Router {
  const router = Router();
  router.get('/apac-broker-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker cancellation validates for the monthly bordereau. */
export function isApacBrokerCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation recalculates after the broker amends the slip. */
export function isApacBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation enriches for the claims handler queue. */
export function isApacBrokerCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation reverses ahead of the audit cut-off. */
export function isApacBrokerCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation extracts before it reaches the ledger. */
export function isApacBrokerCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation posts for the quarter-end accrual. */
export function isApacBrokerCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

