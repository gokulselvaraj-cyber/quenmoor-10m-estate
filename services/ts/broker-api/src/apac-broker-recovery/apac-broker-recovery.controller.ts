// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-recovery - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacBrokerRecoveryService } from './apac-broker-recovery.service';

export function apacBrokerRecoveryRouter(service: ApacBrokerRecoveryService): Router {
  const router = Router();
  router.get('/apac-broker-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker recovery reports on when the vessel changes flag. */
export function isApacBrokerRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery screens for sanction screening. */
export function isApacBrokerRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker recovery re-rates for the claims handler queue. */
export function isApacBrokerRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery validates for the nightly close. */
export function isApacBrokerRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery loads for the monthly bordereau. */
export function isApacBrokerRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

