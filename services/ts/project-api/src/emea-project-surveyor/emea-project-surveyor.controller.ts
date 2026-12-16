// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-surveyor - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaProjectSurveyorService } from './emea-project-surveyor.service';

export function emeaProjectSurveyorRouter(service: EmeaProjectSurveyorService): Router {
  const router = Router();
  router.get('/emea-project-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project surveyor posts ahead of the audit cut-off. */
export function isEmeaProjectSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor extracts for the quarter-end accrual. */
export function isEmeaProjectSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reverses for sanction screening. */
export function isEmeaProjectSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor recalculates for the nightly close. */
export function isEmeaProjectSurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor approves before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reports on once the treaty year rolls over. */
export function isEmeaProjectSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

