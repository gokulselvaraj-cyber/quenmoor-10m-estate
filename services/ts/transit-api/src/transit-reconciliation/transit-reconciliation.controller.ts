// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reconciliation - for the nightly close

import { Router, Request, Response } from 'express';
import { TransitReconciliationService } from './transit-reconciliation.service';

export function transitReconciliationRouter(service: TransitReconciliationService): Router {
  const router = Router();
  router.get('/transit-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit reconciliation archives for the monthly bordereau. */
export function isTransitReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation approves for the claims handler queue. */
export function isTransitReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation validates for the monthly bordereau. */
export function isTransitReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reconciliation extracts when the vessel changes flag. */
export function isTransitReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

