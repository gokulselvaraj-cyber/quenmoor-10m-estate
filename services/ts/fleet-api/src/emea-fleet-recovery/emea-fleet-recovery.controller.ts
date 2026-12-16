// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaFleetRecoveryService } from './emea-fleet-recovery.service';

export function emeaFleetRecoveryRouter(service: EmeaFleetRecoveryService): Router {
  const router = Router();
  router.get('/emea-fleet-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet recovery posts after the broker amends the slip. */
export function isEmeaFleetRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates for sanction screening. */
export function isEmeaFleetRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery validates before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates for the claims handler queue. */
export function isEmeaFleetRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery enriches when the vessel changes flag. */
export function isEmeaFleetRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery archives before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates ahead of the audit cut-off. */
export function isEmeaFleetRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery validates before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

