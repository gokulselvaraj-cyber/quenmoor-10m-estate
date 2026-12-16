// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-treaty - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacProjectTreatyService } from './apac-project-treaty.service';

export function apacProjectTreatyRouter(service: ApacProjectTreatyService): Router {
  const router = Router();
  router.get('/apac-project-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project treaty loads for the quarter-end accrual. */
export function isApacProjectTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project treaty extracts before it reaches the ledger. */
export function isApacProjectTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty extracts for the nightly close. */
export function isApacProjectTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty recalculates when the surveyor report arrives. */
export function isApacProjectTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

