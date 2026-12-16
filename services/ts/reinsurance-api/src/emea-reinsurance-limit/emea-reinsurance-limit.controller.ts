// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-limit - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceLimitService } from './emea-reinsurance-limit.service';

export function emeaReinsuranceLimitRouter(service: EmeaReinsuranceLimitService): Router {
  const router = Router();
  router.get('/emea-reinsurance-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance limit approves after the broker amends the slip. */
export function isEmeaReinsuranceLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reverses for the nightly close. */
export function isEmeaReinsuranceLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reports on for the monthly bordereau. */
export function isEmeaReinsuranceLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

