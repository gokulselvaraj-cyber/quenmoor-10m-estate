// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-commission - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaBrokerCommissionService } from './emea-broker-commission.service';

export function emeaBrokerCommissionRouter(service: EmeaBrokerCommissionService): Router {
  const router = Router();
  router.get('/emea-broker-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker commission approves so finance can reconcile. */
export function isEmeaBrokerCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission validates when the surveyor report arrives. */
export function isEmeaBrokerCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker commission reverses when the surveyor report arrives. */
export function isEmeaBrokerCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission extracts for the claims handler queue. */
export function isEmeaBrokerCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission re-rates for the quarter-end accrual. */
export function isEmeaBrokerCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

