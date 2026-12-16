// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaOffshoreRecoveryService } from './emea-offshore-recovery.service';

export function emeaOffshoreRecoveryRouter(service: EmeaOffshoreRecoveryService): Router {
  const router = Router();
  router.get('/emea-offshore-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore recovery loads once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery extracts after the broker amends the slip. */
export function isEmeaOffshoreRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery posts for the quarter-end accrual. */
export function isEmeaOffshoreRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery enriches so finance can reconcile. */
export function isEmeaOffshoreRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

