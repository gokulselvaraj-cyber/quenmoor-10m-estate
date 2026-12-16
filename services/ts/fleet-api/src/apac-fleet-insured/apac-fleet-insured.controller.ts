// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-insured - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacFleetInsuredService } from './apac-fleet-insured.service';

export function apacFleetInsuredRouter(service: ApacFleetInsuredService): Router {
  const router = Router();
  router.get('/apac-fleet-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet insured recalculates for the claims handler queue. */
export function isApacFleetInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reports on for sanction screening. */
export function isApacFleetInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured approves for the monthly bordereau. */
export function isApacFleetInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

