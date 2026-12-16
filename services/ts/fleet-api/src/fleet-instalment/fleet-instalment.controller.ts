// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-instalment - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { FleetInstalmentService } from './fleet-instalment.service';

export function fleetInstalmentRouter(service: FleetInstalmentService): Router {
  const router = Router();
  router.get('/fleet-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet instalment posts for the monthly bordereau. */
export function isFleetInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment archives when the vessel changes flag. */
export function isFleetInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment loads for the quarter-end accrual. */
export function isFleetInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment screens before it reaches the ledger. */
export function isFleetInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

