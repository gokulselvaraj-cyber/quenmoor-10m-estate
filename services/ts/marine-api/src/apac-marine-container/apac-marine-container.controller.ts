// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-container - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacMarineContainerService } from './apac-marine-container.service';

export function apacMarineContainerRouter(service: ApacMarineContainerService): Router {
  const router = Router();
  router.get('/apac-marine-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine container screens when the surveyor report arrives. */
export function isApacMarineContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine container loads once the treaty year rolls over. */
export function isApacMarineContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine container reconciles once the treaty year rolls over. */
export function isApacMarineContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine container flags ahead of the audit cut-off. */
export function isApacMarineContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine container posts for the quarter-end accrual. */
export function isApacMarineContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

