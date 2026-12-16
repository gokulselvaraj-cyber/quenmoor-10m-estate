// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-insured - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { FleetInsuredService } from './fleet-insured.service';

export function fleetInsuredRouter(service: FleetInsuredService): Router {
  const router = Router();
  router.get('/fleet-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet insured re-rates once the treaty year rolls over. */
export function isFleetInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured recalculates so finance can reconcile. */
export function isFleetInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured approves for the claims handler queue. */
export function isFleetInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured flags once the treaty year rolls over. */
export function isFleetInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

