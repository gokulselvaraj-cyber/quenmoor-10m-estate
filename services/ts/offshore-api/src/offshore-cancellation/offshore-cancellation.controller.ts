// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cancellation - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { OffshoreCancellationService } from './offshore-cancellation.service';

export function offshoreCancellationRouter(service: OffshoreCancellationService): Router {
  const router = Router();
  router.get('/offshore-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore cancellation allocates ahead of the audit cut-off. */
export function isOffshoreCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation reports on for the monthly bordereau. */
export function isOffshoreCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation screens when the surveyor report arrives. */
export function isOffshoreCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation extracts once the treaty year rolls over. */
export function isOffshoreCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation archives after the broker amends the slip. */
export function isOffshoreCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

