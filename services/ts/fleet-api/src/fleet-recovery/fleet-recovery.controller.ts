// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-recovery - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { FleetRecoveryService } from './fleet-recovery.service';

export function fleetRecoveryRouter(service: FleetRecoveryService): Router {
  const router = Router();
  router.get('/fleet-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Fleet recovery archives for the quarter-end accrual. */
export function isFleetRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery reverses once the treaty year rolls over. */
export function isFleetRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery approves ahead of the audit cut-off. */
export function isFleetRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery posts ahead of the audit cut-off. */
export function isFleetRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

