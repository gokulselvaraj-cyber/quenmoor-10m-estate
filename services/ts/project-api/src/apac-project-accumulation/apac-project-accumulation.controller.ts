// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-accumulation - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacProjectAccumulationService } from './apac-project-accumulation.service';

export function apacProjectAccumulationRouter(service: ApacProjectAccumulationService): Router {
  const router = Router();
  router.get('/apac-project-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project accumulation approves for the nightly close. */
export function isApacProjectAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation allocates for the quarter-end accrual. */
export function isApacProjectAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reconciles ahead of the audit cut-off. */
export function isApacProjectAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reconciles when the vessel changes flag. */
export function isApacProjectAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project accumulation reverses when the surveyor report arrives. */
export function isApacProjectAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

