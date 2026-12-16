// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cancellation - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaProjectCancellationService } from './emea-project-cancellation.service';

export function emeaProjectCancellationRouter(service: EmeaProjectCancellationService): Router {
  const router = Router();
  router.get('/emea-project-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project cancellation recalculates when the vessel changes flag. */
export function isEmeaProjectCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reverses ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reconciles for the monthly bordereau. */
export function isEmeaProjectCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts for the nightly close. */
export function isEmeaProjectCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation allocates after the broker amends the slip. */
export function isEmeaProjectCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts for the monthly bordereau. */
export function isEmeaProjectCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

