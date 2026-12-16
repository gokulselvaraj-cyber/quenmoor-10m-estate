// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-surveyor - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacReinsuranceSurveyorService } from './apac-reinsurance-surveyor.service';

export function apacReinsuranceSurveyorRouter(service: ApacReinsuranceSurveyorService): Router {
  const router = Router();
  router.get('/apac-reinsurance-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance surveyor approves when the surveyor report arrives. */
export function isApacReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reconciles for sanction screening. */
export function isApacReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor loads after the broker amends the slip. */
export function isApacReinsuranceSurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

