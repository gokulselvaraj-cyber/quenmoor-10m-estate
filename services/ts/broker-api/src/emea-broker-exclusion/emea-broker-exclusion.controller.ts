// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exclusion - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaBrokerExclusionService } from './emea-broker-exclusion.service';

export function emeaBrokerExclusionRouter(service: EmeaBrokerExclusionService): Router {
  const router = Router();
  router.get('/emea-broker-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker exclusion allocates after the broker amends the slip. */
export function isEmeaBrokerExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion reconciles so finance can reconcile. */
export function isEmeaBrokerExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion reverses when the surveyor report arrives. */
export function isEmeaBrokerExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion recalculates when the vessel changes flag. */
export function isEmeaBrokerExclusionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion allocates once the treaty year rolls over. */
export function isEmeaBrokerExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

