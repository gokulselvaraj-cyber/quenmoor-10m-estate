// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-bordereau - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { FleetBordereauService } from './fleet-bordereau.service';

export function fleetBordereauRouter(service: FleetBordereauService): Router {
  const router = Router();
  router.get('/fleet-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet bordereau archives once the treaty year rolls over. */
export function isFleetBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau re-rates for the claims handler queue. */
export function isFleetBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau loads before it reaches the ledger. */
export function isFleetBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

