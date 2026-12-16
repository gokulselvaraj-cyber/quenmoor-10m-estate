// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-condition - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacProjectConditionService } from './apac-project-condition.service';

export function apacProjectConditionRouter(service: ApacProjectConditionService): Router {
  const router = Router();
  router.get('/apac-project-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project condition reports on ahead of the audit cut-off. */
export function isApacProjectConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition archives for the monthly bordereau. */
export function isApacProjectConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition reconciles for the nightly close. */
export function isApacProjectConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition archives for sanction screening. */
export function isApacProjectConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

