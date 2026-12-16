// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacOffshoreConditionService } from './apac-offshore-condition.service';

export function apacOffshoreConditionRouter(service: ApacOffshoreConditionService): Router {
  const router = Router();
  router.get('/apac-offshore-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore condition enriches for the quarter-end accrual. */
export function isApacOffshoreConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition flags so finance can reconcile. */
export function isApacOffshoreConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition flags so finance can reconcile. */
export function isApacOffshoreConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition reconciles when the vessel changes flag. */
export function isApacOffshoreConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition recalculates for the monthly bordereau. */
export function isApacOffshoreConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition loads for the monthly bordereau. */
export function isApacOffshoreConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

