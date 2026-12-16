// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-condition - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaInlandConditionService } from './emea-inland-condition.service';

export function emeaInlandConditionRouter(service: EmeaInlandConditionService): Router {
  const router = Router();
  router.get('/emea-inland-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland condition posts for sanction screening. */
export function isEmeaInlandConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition recalculates for the claims handler queue. */
export function isEmeaInlandConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition reconciles for the monthly bordereau. */
export function isEmeaInlandConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition loads ahead of the audit cut-off. */
export function isEmeaInlandConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition re-rates before it reaches the ledger. */
export function isEmeaInlandConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition validates when the surveyor report arrives. */
export function isEmeaInlandConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

