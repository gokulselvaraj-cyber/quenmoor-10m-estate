// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacFleetSlipService } from './apac-fleet-slip.service';

export function apacFleetSlipRouter(service: ApacFleetSlipService): Router {
  const router = Router();
  router.get('/apac-fleet-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet slip recalculates for the quarter-end accrual. */
export function isApacFleetSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip loads after the broker amends the slip. */
export function isApacFleetSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip extracts for the claims handler queue. */
export function isApacFleetSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet slip flags so finance can reconcile. */
export function isApacFleetSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

