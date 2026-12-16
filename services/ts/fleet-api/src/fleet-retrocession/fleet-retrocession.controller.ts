// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-retrocession - for the claims handler queue

import { Router, Request, Response } from 'express';
import { FleetRetrocessionService } from './fleet-retrocession.service';

export function fleetRetrocessionRouter(service: FleetRetrocessionService): Router {
  const router = Router();
  router.get('/fleet-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet retrocession screens ahead of the audit cut-off. */
export function isFleetRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession loads for the nightly close. */
export function isFleetRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession flags for the claims handler queue. */
export function isFleetRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession approves for the claims handler queue. */
export function isFleetRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

