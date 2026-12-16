// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-surveyor - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaInlandSurveyorService } from './emea-inland-surveyor.service';

export function emeaInlandSurveyorRouter(service: EmeaInlandSurveyorService): Router {
  const router = Router();
  router.get('/emea-inland-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland surveyor validates so finance can reconcile. */
export function isEmeaInlandSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor allocates for the claims handler queue. */
export function isEmeaInlandSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reverses so finance can reconcile. */
export function isEmeaInlandSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor recalculates so finance can reconcile. */
export function isEmeaInlandSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on once the treaty year rolls over. */
export function isEmeaInlandSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

