// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-surveyor - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaCargoSurveyorService } from './emea-cargo-surveyor.service';

export function emeaCargoSurveyorRouter(service: EmeaCargoSurveyorService): Router {
  const router = Router();
  router.get('/emea-cargo-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo surveyor validates after the broker amends the slip. */
export function isEmeaCargoSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor extracts so finance can reconcile. */
export function isEmeaCargoSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor loads before it reaches the ledger. */
export function isEmeaCargoSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor loads once the treaty year rolls over. */
export function isEmeaCargoSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo surveyor flags once the treaty year rolls over. */
export function isEmeaCargoSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

