// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaLiabilityReconciliationService } from './emea-liability-reconciliation.service';

export function emeaLiabilityReconciliationRouter(service: EmeaLiabilityReconciliationService): Router {
  const router = Router();
  router.get('/emea-liability-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability reconciliation reconciles when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation allocates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation flags for sanction screening. */
export function isEmeaLiabilityReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation archives when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

