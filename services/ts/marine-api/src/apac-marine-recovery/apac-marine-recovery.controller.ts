// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-recovery - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacMarineRecoveryService } from './apac-marine-recovery.service';

export function apacMarineRecoveryRouter(service: ApacMarineRecoveryService): Router {
  const router = Router();
  router.get('/apac-marine-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine recovery allocates for the nightly close. */
export function isApacMarineRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine recovery extracts for the claims handler queue. */
export function isApacMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine recovery approves so finance can reconcile. */
export function isApacMarineRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

