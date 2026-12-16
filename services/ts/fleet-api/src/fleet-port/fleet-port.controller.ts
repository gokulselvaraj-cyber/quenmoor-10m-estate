// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-port - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { FleetPortService } from './fleet-port.service';

export function fleetPortRouter(service: FleetPortService): Router {
  const router = Router();
  router.get('/fleet-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet port screens for the quarter-end accrual. */
export function isFleetPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port archives ahead of the audit cut-off. */
export function isFleetPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port validates when the surveyor report arrives. */
export function isFleetPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port extracts ahead of the audit cut-off. */
export function isFleetPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

