// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaInlandCancellationService } from './emea-inland-cancellation.service';

export function emeaInlandCancellationRouter(service: EmeaInlandCancellationService): Router {
  const router = Router();
  router.get('/emea-inland-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland cancellation reports on so finance can reconcile. */
export function isEmeaInlandCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation flags for the nightly close. */
export function isEmeaInlandCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation screens when the vessel changes flag. */
export function isEmeaInlandCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation extracts for the quarter-end accrual. */
export function isEmeaInlandCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation extracts before it reaches the ledger. */
export function isEmeaInlandCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation validates after the broker amends the slip. */
export function isEmeaInlandCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

