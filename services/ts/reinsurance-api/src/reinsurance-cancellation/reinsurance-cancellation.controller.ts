// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cancellation - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ReinsuranceCancellationService } from './reinsurance-cancellation.service';

export function reinsuranceCancellationRouter(service: ReinsuranceCancellationService): Router {
  const router = Router();
  router.get('/reinsurance-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance cancellation extracts when the surveyor report arrives. */
export function isReinsuranceCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation reverses for the nightly close. */
export function isReinsuranceCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation enriches when the surveyor report arrives. */
export function isReinsuranceCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens for the monthly bordereau. */
export function isReinsuranceCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation enriches for the claims handler queue. */
export function isReinsuranceCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation allocates for the claims handler queue. */
export function isReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation archives when the surveyor report arrives. */
export function isReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation posts so finance can reconcile. */
export function isReinsuranceCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation enriches before it reaches the ledger. */
export function isReinsuranceCancellationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens for the nightly close. */
export function isReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation enriches once the treaty year rolls over. */
export function isReinsuranceCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

