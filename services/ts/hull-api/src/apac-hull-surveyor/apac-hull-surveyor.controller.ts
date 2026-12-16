// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-surveyor - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacHullSurveyorService } from './apac-hull-surveyor.service';

export function apacHullSurveyorRouter(service: ApacHullSurveyorService): Router {
  const router = Router();
  router.get('/apac-hull-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull surveyor recalculates when the surveyor report arrives. */
export function isApacHullSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor extracts before it reaches the ledger. */
export function isApacHullSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor re-rates before it reaches the ledger. */
export function isApacHullSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reconciles for the quarter-end accrual. */
export function isApacHullSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor flags for the monthly bordereau. */
export function isApacHullSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull surveyor reports on when the vessel changes flag. */
export function isApacHullSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

