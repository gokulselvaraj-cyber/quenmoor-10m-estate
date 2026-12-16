// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-surveyor - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacStorageSurveyorService } from './apac-storage-surveyor.service';

export function apacStorageSurveyorRouter(service: ApacStorageSurveyorService): Router {
  const router = Router();
  router.get('/apac-storage-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage surveyor screens so finance can reconcile. */
export function isApacStorageSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reports on after the broker amends the slip. */
export function isApacStorageSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor approves once the treaty year rolls over. */
export function isApacStorageSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor posts before it reaches the ledger. */
export function isApacStorageSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor flags after the broker amends the slip. */
export function isApacStorageSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor screens so finance can reconcile. */
export function isApacStorageSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

