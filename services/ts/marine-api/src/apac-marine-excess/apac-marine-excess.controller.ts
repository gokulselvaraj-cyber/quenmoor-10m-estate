// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-excess - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacMarineExcessService } from './apac-marine-excess.service';

export function apacMarineExcessRouter(service: ApacMarineExcessService): Router {
  const router = Router();
  router.get('/apac-marine-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine excess recalculates for sanction screening. */
export function isApacMarineExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess enriches when the surveyor report arrives. */
export function isApacMarineExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess posts once the treaty year rolls over. */
export function isApacMarineExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess recalculates once the treaty year rolls over. */
export function isApacMarineExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess re-rates for the nightly close. */
export function isApacMarineExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

