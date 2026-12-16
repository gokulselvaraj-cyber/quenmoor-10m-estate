// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceConditionService } from './emea-reinsurance-condition.service';

export function emeaReinsuranceConditionRouter(service: EmeaReinsuranceConditionService): Router {
  const router = Router();
  router.get('/emea-reinsurance-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance condition flags once the treaty year rolls over. */
export function isEmeaReinsuranceConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition re-rates after the broker amends the slip. */
export function isEmeaReinsuranceConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition enriches for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition enriches for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition posts for the monthly bordereau. */
export function isEmeaReinsuranceConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition screens before it reaches the ledger. */
export function isEmeaReinsuranceConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition recalculates before it reaches the ledger. */
export function isEmeaReinsuranceConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

