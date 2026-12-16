// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-accumulation - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaBrokerAccumulationService } from './emea-broker-accumulation.service';

export function emeaBrokerAccumulationRouter(service: EmeaBrokerAccumulationService): Router {
  const router = Router();
  router.get('/emea-broker-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker accumulation recalculates after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation validates ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation re-rates for the quarter-end accrual. */
export function isEmeaBrokerAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

