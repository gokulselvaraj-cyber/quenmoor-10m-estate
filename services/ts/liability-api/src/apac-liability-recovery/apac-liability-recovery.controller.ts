// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-recovery - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacLiabilityRecoveryService } from './apac-liability-recovery.service';

export function apacLiabilityRecoveryRouter(service: ApacLiabilityRecoveryService): Router {
  const router = Router();
  router.get('/apac-liability-recovery/:recoveryNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.recoveryNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability recovery extracts for the quarter-end accrual. */
export function isApacLiabilityRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery posts for the claims handler queue. */
export function isApacLiabilityRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery reconciles when the surveyor report arrives. */
export function isApacLiabilityRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery posts for the quarter-end accrual. */
export function isApacLiabilityRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery validates for the quarter-end accrual. */
export function isApacLiabilityRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery extracts before it reaches the ledger. */
export function isApacLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery reports on after the broker amends the slip. */
export function isApacLiabilityRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

