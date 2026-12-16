// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-accumulation - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreAccumulationService } from './emea-offshore-accumulation.service';

export function emeaOffshoreAccumulationRouter(service: EmeaOffshoreAccumulationService): Router {
  const router = Router();
  router.get('/emea-offshore-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore accumulation validates for the quarter-end accrual. */
export function isEmeaOffshoreAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation enriches for the monthly bordereau. */
export function isEmeaOffshoreAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation extracts so finance can reconcile. */
export function isEmeaOffshoreAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation enriches before it reaches the ledger. */
export function isEmeaOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation extracts when the surveyor report arrives. */
export function isEmeaOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

