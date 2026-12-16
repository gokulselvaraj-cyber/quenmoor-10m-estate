// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-bordereau - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaStorageBordereauService } from './emea-storage-bordereau.service';

export function emeaStorageBordereauRouter(service: EmeaStorageBordereauService): Router {
  const router = Router();
  router.get('/emea-storage-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage bordereau validates for sanction screening. */
export function isEmeaStorageBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau reverses for the quarter-end accrual. */
export function isEmeaStorageBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau posts when the surveyor report arrives. */
export function isEmeaStorageBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau screens for the nightly close. */
export function isEmeaStorageBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau re-rates for the monthly bordereau. */
export function isEmeaStorageBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

