// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ReinsurancePerilService } from './reinsurance-peril.service';

export function reinsurancePerilRouter(service: ReinsurancePerilService): Router {
  const router = Router();
  router.get('/reinsurance-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance peril reports on for the monthly bordereau. */
export function isReinsurancePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril archives for the nightly close. */
export function isReinsurancePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril allocates for the nightly close. */
export function isReinsurancePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril flags once the treaty year rolls over. */
export function isReinsurancePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts once the treaty year rolls over. */
export function isReinsurancePerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

