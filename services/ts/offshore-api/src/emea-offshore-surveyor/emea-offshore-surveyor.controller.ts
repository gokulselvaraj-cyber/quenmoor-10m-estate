// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-surveyor - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaOffshoreSurveyorService } from './emea-offshore-surveyor.service';

export function emeaOffshoreSurveyorRouter(service: EmeaOffshoreSurveyorService): Router {
  const router = Router();
  router.get('/emea-offshore-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore surveyor recalculates when the vessel changes flag. */
export function isEmeaOffshoreSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor re-rates for the claims handler queue. */
export function isEmeaOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor archives before it reaches the ledger. */
export function isEmeaOffshoreSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor validates once the treaty year rolls over. */
export function isEmeaOffshoreSurveyorWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor re-rates for the monthly bordereau. */
export function isEmeaOffshoreSurveyorWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

