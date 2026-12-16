// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-surveyor - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaHullSurveyorService } from './emea-hull-surveyor.service';

export function emeaHullSurveyorRouter(service: EmeaHullSurveyorService): Router {
  const router = Router();
  router.get('/emea-hull-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull surveyor recalculates when the vessel changes flag. */
export function isEmeaHullSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reverses after the broker amends the slip. */
export function isEmeaHullSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor validates for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reports on for the nightly close. */
export function isEmeaHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor enriches before it reaches the ledger. */
export function isEmeaHullSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

