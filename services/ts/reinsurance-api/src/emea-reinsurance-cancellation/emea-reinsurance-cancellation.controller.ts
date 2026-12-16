// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cancellation - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceCancellationService } from './emea-reinsurance-cancellation.service';

export function emeaReinsuranceCancellationRouter(service: EmeaReinsuranceCancellationService): Router {
  const router = Router();
  router.get('/emea-reinsurance-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance cancellation reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation posts once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation archives once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation flags for the claims handler queue. */
export function isEmeaReinsuranceCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation reconciles for the claims handler queue. */
export function isEmeaReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation approves once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation archives for the monthly bordereau. */
export function isEmeaReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation approves for the nightly close. */
export function isEmeaReinsuranceCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

