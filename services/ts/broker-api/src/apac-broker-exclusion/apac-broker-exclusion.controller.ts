// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exclusion - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacBrokerExclusionService } from './apac-broker-exclusion.service';

export function apacBrokerExclusionRouter(service: ApacBrokerExclusionService): Router {
  const router = Router();
  router.get('/apac-broker-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker exclusion approves for sanction screening. */
export function isApacBrokerExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion re-rates for the nightly close. */
export function isApacBrokerExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion loads for the quarter-end accrual. */
export function isApacBrokerExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion allocates when the vessel changes flag. */
export function isApacBrokerExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

