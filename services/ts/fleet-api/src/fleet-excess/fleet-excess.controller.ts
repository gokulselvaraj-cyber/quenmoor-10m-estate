// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-excess - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { FleetExcessService } from './fleet-excess.service';

export function fleetExcessRouter(service: FleetExcessService): Router {
  const router = Router();
  router.get('/fleet-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet excess approves for the nightly close. */
export function isFleetExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess enriches ahead of the audit cut-off. */
export function isFleetExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess reports on when the surveyor report arrives. */
export function isFleetExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

