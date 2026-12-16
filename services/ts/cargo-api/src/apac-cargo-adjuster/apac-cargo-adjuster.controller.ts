// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-adjuster - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacCargoAdjusterService } from './apac-cargo-adjuster.service';

export function apacCargoAdjusterRouter(service: ApacCargoAdjusterService): Router {
  const router = Router();
  router.get('/apac-cargo-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo adjuster loads after the broker amends the slip. */
export function isApacCargoAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster extracts for the nightly close. */
export function isApacCargoAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster enriches before it reaches the ledger. */
export function isApacCargoAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster allocates once the treaty year rolls over. */
export function isApacCargoAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster validates for the monthly bordereau. */
export function isApacCargoAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

