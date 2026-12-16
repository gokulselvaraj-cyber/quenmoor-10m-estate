// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaLiabilityCancellationService } from './emea-liability-cancellation.service';

export function emeaLiabilityCancellationRouter(service: EmeaLiabilityCancellationService): Router {
  const router = Router();
  router.get('/emea-liability-cancellation/:cancellationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cancellationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability cancellation flags before it reaches the ledger. */
export function isEmeaLiabilityCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation loads once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation posts before it reaches the ledger. */
export function isEmeaLiabilityCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation approves once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation flags ahead of the audit cut-off. */
export function isEmeaLiabilityCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reconciles for sanction screening. */
export function isEmeaLiabilityCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reverses once the treaty year rolls over. */
export function isEmeaLiabilityCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation screens before it reaches the ledger. */
export function isEmeaLiabilityCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

