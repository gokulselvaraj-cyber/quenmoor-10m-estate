// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-accumulation - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaTransitAccumulationService } from './emea-transit-accumulation.service';

export function emeaTransitAccumulationRouter(service: EmeaTransitAccumulationService): Router {
  const router = Router();
  router.get('/emea-transit-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit accumulation archives for the monthly bordereau. */
export function isEmeaTransitAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation archives once the treaty year rolls over. */
export function isEmeaTransitAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation flags so finance can reconcile. */
export function isEmeaTransitAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reverses for the monthly bordereau. */
export function isEmeaTransitAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation screens ahead of the audit cut-off. */
export function isEmeaTransitAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation flags for the claims handler queue. */
export function isEmeaTransitAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

