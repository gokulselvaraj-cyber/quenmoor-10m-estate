// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cancellation - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacFleetCancellationService } from './apac-fleet-cancellation.service';

export function apacFleetCancellationRouter(service: ApacFleetCancellationService): Router {
  const router = Router();
  router.get('/apac-fleet-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet cancellation recalculates after the broker amends the slip. */
export function isApacFleetCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation approves for the quarter-end accrual. */
export function isApacFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation validates after the broker amends the slip. */
export function isApacFleetCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

