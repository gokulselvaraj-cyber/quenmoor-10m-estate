// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-reconciliation - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacOffshoreReconciliationService } from './apac-offshore-reconciliation.service';

export function apacOffshoreReconciliationRouter(service: ApacOffshoreReconciliationService): Router {
  const router = Router();
  router.get('/apac-offshore-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore reconciliation approves for sanction screening. */
export function isApacOffshoreReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation allocates before it reaches the ledger. */
export function isApacOffshoreReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation allocates when the vessel changes flag. */
export function isApacOffshoreReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation approves so finance can reconcile. */
export function isApacOffshoreReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

