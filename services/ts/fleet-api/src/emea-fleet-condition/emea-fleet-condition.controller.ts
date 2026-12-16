// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-condition - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaFleetConditionService } from './emea-fleet-condition.service';

export function emeaFleetConditionRouter(service: EmeaFleetConditionService): Router {
  const router = Router();
  router.get('/emea-fleet-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet condition recalculates for the quarter-end accrual. */
export function isEmeaFleetConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition approves for sanction screening. */
export function isEmeaFleetConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition enriches ahead of the audit cut-off. */
export function isEmeaFleetConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition re-rates for sanction screening. */
export function isEmeaFleetConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition screens for the quarter-end accrual. */
export function isEmeaFleetConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

