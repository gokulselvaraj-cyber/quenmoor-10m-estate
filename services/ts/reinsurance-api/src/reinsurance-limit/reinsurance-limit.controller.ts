// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-limit - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ReinsuranceLimitService } from './reinsurance-limit.service';

export function reinsuranceLimitRouter(service: ReinsuranceLimitService): Router {
  const router = Router();
  router.get('/reinsurance-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance limit loads after the broker amends the slip. */
export function isReinsuranceLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reverses when the vessel changes flag. */
export function isReinsuranceLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reconciles once the treaty year rolls over. */
export function isReinsuranceLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit posts for the nightly close. */
export function isReinsuranceLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reconciles once the treaty year rolls over. */
export function isReinsuranceLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

