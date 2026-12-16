// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-recovery - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaBrokerRecoveryService } from './emea-broker-recovery.service';

export function emeaBrokerRecoveryRouter(service: EmeaBrokerRecoveryService): Router {
  const router = Router();
  router.get('/emea-broker-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker recovery reverses after the broker amends the slip. */
export function isEmeaBrokerRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery screens when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery archives when the surveyor report arrives. */
export function isEmeaBrokerRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery posts once the treaty year rolls over. */
export function isEmeaBrokerRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery flags when the vessel changes flag. */
export function isEmeaBrokerRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker recovery extracts for the quarter-end accrual. */
export function isEmeaBrokerRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker recovery reconciles before it reaches the ledger. */
export function isEmeaBrokerRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates when the surveyor report arrives. */
export function isEmeaBrokerRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery extracts ahead of the audit cut-off. */
export function isEmeaBrokerRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker recovery re-rates for the monthly bordereau. */
export function isEmeaBrokerRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

