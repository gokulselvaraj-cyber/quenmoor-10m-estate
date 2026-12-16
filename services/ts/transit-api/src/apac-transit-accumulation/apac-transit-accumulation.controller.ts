// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-accumulation - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacTransitAccumulationService } from './apac-transit-accumulation.service';

export function apacTransitAccumulationRouter(service: ApacTransitAccumulationService): Router {
  const router = Router();
  router.get('/apac-transit-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit accumulation reverses after the broker amends the slip. */
export function isApacTransitAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation extracts for the nightly close. */
export function isApacTransitAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit accumulation archives before it reaches the ledger. */
export function isApacTransitAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

