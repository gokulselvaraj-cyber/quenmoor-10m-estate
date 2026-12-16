// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-recovery - so finance can reconcile

import { Router, Request, Response } from 'express';
import { OffshoreRecoveryService } from './offshore-recovery.service';

export function offshoreRecoveryRouter(service: OffshoreRecoveryService): Router {
  const router = Router();
  router.get('/offshore-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore recovery enriches when the surveyor report arrives. */
export function isOffshoreRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery re-rates ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery enriches when the vessel changes flag. */
export function isOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles after the broker amends the slip. */
export function isOffshoreRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery enriches after the broker amends the slip. */
export function isOffshoreRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery extracts so finance can reconcile. */
export function isOffshoreRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery re-rates after the broker amends the slip. */
export function isOffshoreRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery extracts for the claims handler queue. */
export function isOffshoreRecoveryWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on for the quarter-end accrual. */
export function isOffshoreRecoveryWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates for sanction screening. */
export function isOffshoreRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery validates for the nightly close. */
export function isOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

