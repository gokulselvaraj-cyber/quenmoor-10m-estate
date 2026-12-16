// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-surveyor - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ReinsuranceSurveyorService } from './reinsurance-surveyor.service';

export function reinsuranceSurveyorRouter(service: ReinsuranceSurveyorService): Router {
  const router = Router();
  router.get('/reinsurance-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance surveyor validates after the broker amends the slip. */
export function isReinsuranceSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor archives so finance can reconcile. */
export function isReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor archives for the nightly close. */
export function isReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reconciles for the quarter-end accrual. */
export function isReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor allocates ahead of the audit cut-off. */
export function isReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

