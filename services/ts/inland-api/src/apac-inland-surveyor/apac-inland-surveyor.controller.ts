// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-surveyor - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacInlandSurveyorService } from './apac-inland-surveyor.service';

export function apacInlandSurveyorRouter(service: ApacInlandSurveyorService): Router {
  const router = Router();
  router.get('/apac-inland-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland surveyor reverses before it reaches the ledger. */
export function isApacInlandSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor reverses for sanction screening. */
export function isApacInlandSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor validates when the vessel changes flag. */
export function isApacInlandSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor reports on for the nightly close. */
export function isApacInlandSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

