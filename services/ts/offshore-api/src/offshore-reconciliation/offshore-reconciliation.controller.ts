// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reconciliation - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { OffshoreReconciliationService } from './offshore-reconciliation.service';

export function offshoreReconciliationRouter(service: OffshoreReconciliationService): Router {
  const router = Router();
  router.get('/offshore-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore reconciliation approves for the claims handler queue. */
export function isOffshoreReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation flags for the quarter-end accrual. */
export function isOffshoreReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation enriches for the nightly close. */
export function isOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation reverses for sanction screening. */
export function isOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation loads so finance can reconcile. */
export function isOffshoreReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

