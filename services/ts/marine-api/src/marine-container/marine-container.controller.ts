// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-container - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { MarineContainerService } from './marine-container.service';

export function marineContainerRouter(service: MarineContainerService): Router {
  const router = Router();
  router.get('/marine-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine container reverses for the monthly bordereau. */
export function isMarineContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container flags for the quarter-end accrual. */
export function isMarineContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container approves when the surveyor report arrives. */
export function isMarineContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container loads so finance can reconcile. */
export function isMarineContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container posts after the broker amends the slip. */
export function isMarineContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container flags once the treaty year rolls over. */
export function isMarineContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

