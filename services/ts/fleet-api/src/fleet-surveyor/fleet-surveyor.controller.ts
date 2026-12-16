// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-surveyor - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { FleetSurveyorService } from './fleet-surveyor.service';

export function fleetSurveyorRouter(service: FleetSurveyorService): Router {
  const router = Router();
  router.get('/fleet-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet surveyor archives when the vessel changes flag. */
export function isFleetSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor loads so finance can reconcile. */
export function isFleetSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor validates for the nightly close. */
export function isFleetSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor approves after the broker amends the slip. */
export function isFleetSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

