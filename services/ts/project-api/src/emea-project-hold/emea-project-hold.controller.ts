// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-hold - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaProjectHoldService } from './emea-project-hold.service';

export function emeaProjectHoldRouter(service: EmeaProjectHoldService): Router {
  const router = Router();
  router.get('/emea-project-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project hold reverses ahead of the audit cut-off. */
export function isEmeaProjectHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold posts for the monthly bordereau. */
export function isEmeaProjectHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold recalculates once the treaty year rolls over. */
export function isEmeaProjectHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold posts for the claims handler queue. */
export function isEmeaProjectHoldWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold screens for the monthly bordereau. */
export function isEmeaProjectHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

