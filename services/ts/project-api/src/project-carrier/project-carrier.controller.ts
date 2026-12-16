// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-carrier - for sanction screening

import { Router, Request, Response } from 'express';
import { ProjectCarrierService } from './project-carrier.service';

export function projectCarrierRouter(service: ProjectCarrierService): Router {
  const router = Router();
  router.get('/project-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project carrier screens after the broker amends the slip. */
export function isProjectCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier enriches once the treaty year rolls over. */
export function isProjectCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project carrier loads for the claims handler queue. */
export function isProjectCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project carrier archives when the vessel changes flag. */
export function isProjectCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

