// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-container - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacStorageContainerService } from './apac-storage-container.service';

export function apacStorageContainerRouter(service: ApacStorageContainerService): Router {
  const router = Router();
  router.get('/apac-storage-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage container enriches for the nightly close. */
export function isApacStorageContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container reconciles for the quarter-end accrual. */
export function isApacStorageContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage container extracts for sanction screening. */
export function isApacStorageContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

