// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reconciliation - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { CargoReconciliationService } from './cargo-reconciliation.service';

export function cargoReconciliationRouter(service: CargoReconciliationService): Router {
  const router = Router();
  router.get('/cargo-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo reconciliation validates for the claims handler queue. */
export function isCargoReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reconciles once the treaty year rolls over. */
export function isCargoReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation screens so finance can reconcile. */
export function isCargoReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation allocates ahead of the audit cut-off. */
export function isCargoReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

