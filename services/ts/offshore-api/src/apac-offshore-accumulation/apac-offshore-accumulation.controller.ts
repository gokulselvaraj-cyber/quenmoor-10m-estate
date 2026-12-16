// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-accumulation - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacOffshoreAccumulationService } from './apac-offshore-accumulation.service';

export function apacOffshoreAccumulationRouter(service: ApacOffshoreAccumulationService): Router {
  const router = Router();
  router.get('/apac-offshore-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore accumulation approves for the claims handler queue. */
export function isApacOffshoreAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation extracts for the monthly bordereau. */
export function isApacOffshoreAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation recalculates for the nightly close. */
export function isApacOffshoreAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

