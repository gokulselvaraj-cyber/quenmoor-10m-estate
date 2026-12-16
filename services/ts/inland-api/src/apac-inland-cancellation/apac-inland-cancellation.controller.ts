// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cancellation - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacInlandCancellationService } from './apac-inland-cancellation.service';

export function apacInlandCancellationRouter(service: ApacInlandCancellationService): Router {
  const router = Router();
  router.get('/apac-inland-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland cancellation re-rates for the quarter-end accrual. */
export function isApacInlandCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation validates when the surveyor report arrives. */
export function isApacInlandCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation posts when the surveyor report arrives. */
export function isApacInlandCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reports on for the claims handler queue. */
export function isApacInlandCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

