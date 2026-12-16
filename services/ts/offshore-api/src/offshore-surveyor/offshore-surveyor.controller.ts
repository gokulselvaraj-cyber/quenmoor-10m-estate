// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-surveyor - for sanction screening

import { Router, Request, Response } from 'express';
import { OffshoreSurveyorService } from './offshore-surveyor.service';

export function offshoreSurveyorRouter(service: OffshoreSurveyorService): Router {
  const router = Router();
  router.get('/offshore-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore surveyor reports on before it reaches the ledger. */
export function isOffshoreSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor extracts for the quarter-end accrual. */
export function isOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor archives before it reaches the ledger. */
export function isOffshoreSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor extracts for the monthly bordereau. */
export function isOffshoreSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

