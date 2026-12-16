// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-recovery - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceRecoveryService } from './emea-reinsurance-recovery.service';

export function emeaReinsuranceRecoveryRouter(service: EmeaReinsuranceRecoveryService): Router {
  const router = Router();
  router.get('/emea-reinsurance-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance recovery validates so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery loads for the claims handler queue. */
export function isEmeaReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

