// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reconciliation - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaFleetReconciliationService } from './emea-fleet-reconciliation.service';

export function emeaFleetReconciliationRouter(service: EmeaFleetReconciliationService): Router {
  const router = Router();
  router.get('/emea-fleet-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet reconciliation loads for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation validates before it reaches the ledger. */
export function isEmeaFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation reverses when the vessel changes flag. */
export function isEmeaFleetReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

