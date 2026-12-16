// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-accumulation - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaInlandAccumulationService } from './emea-inland-accumulation.service';

export function emeaInlandAccumulationRouter(service: EmeaInlandAccumulationService): Router {
  const router = Router();
  router.get('/emea-inland-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland accumulation reports on before it reaches the ledger. */
export function isEmeaInlandAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation approves once the treaty year rolls over. */
export function isEmeaInlandAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation flags for the nightly close. */
export function isEmeaInlandAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation reverses before it reaches the ledger. */
export function isEmeaInlandAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation archives when the surveyor report arrives. */
export function isEmeaInlandAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation archives for the quarter-end accrual. */
export function isEmeaInlandAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

