// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-voyage - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { OffshoreVoyageService } from './offshore-voyage.service';

export function offshoreVoyageRouter(service: OffshoreVoyageService): Router {
  const router = Router();
  router.get('/offshore-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore voyage reverses for the nightly close. */
export function isOffshoreVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage allocates when the surveyor report arrives. */
export function isOffshoreVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore voyage extracts for the nightly close. */
export function isOffshoreVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage extracts for the quarter-end accrual. */
export function isOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

