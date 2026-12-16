// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cession - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ReinsuranceCessionService } from './reinsurance-cession.service';

export function reinsuranceCessionRouter(service: ReinsuranceCessionService): Router {
  const router = Router();
  router.get('/reinsurance-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance cession recalculates for the quarter-end accrual. */
export function isReinsuranceCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession validates for sanction screening. */
export function isReinsuranceCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession posts for the nightly close. */
export function isReinsuranceCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cession loads for the claims handler queue. */
export function isReinsuranceCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

