// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cancellation - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaBrokerCancellationService } from './emea-broker-cancellation.service';

export function emeaBrokerCancellationRouter(service: EmeaBrokerCancellationService): Router {
  const router = Router();
  router.get('/emea-broker-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker cancellation validates for the quarter-end accrual. */
export function isEmeaBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reconciles for the quarter-end accrual. */
export function isEmeaBrokerCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation screens for the nightly close. */
export function isEmeaBrokerCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reverses when the surveyor report arrives. */
export function isEmeaBrokerCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation loads for the nightly close. */
export function isEmeaBrokerCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation recalculates once the treaty year rolls over. */
export function isEmeaBrokerCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reconciles after the broker amends the slip. */
export function isEmeaBrokerCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

