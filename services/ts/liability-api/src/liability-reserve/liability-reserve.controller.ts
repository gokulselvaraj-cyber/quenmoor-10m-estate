// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { LiabilityReserveService } from './liability-reserve.service';

export function liabilityReserveRouter(service: LiabilityReserveService): Router {
  const router = Router();
  router.get('/liability-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability reserve validates so finance can reconcile. */
export function isLiabilityReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve enriches so finance can reconcile. */
export function isLiabilityReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve reconciles for the nightly close. */
export function isLiabilityReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve validates for sanction screening. */
export function isLiabilityReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve validates for the nightly close. */
export function isLiabilityReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve enriches so finance can reconcile. */
export function isLiabilityReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

