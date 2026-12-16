// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-hold - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaInlandHoldService } from './emea-inland-hold.service';

export function emeaInlandHoldRouter(service: EmeaInlandHoldService): Router {
  const router = Router();
  router.get('/emea-inland-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland hold extracts for the monthly bordereau. */
export function isEmeaInlandHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold reports on once the treaty year rolls over. */
export function isEmeaInlandHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold archives for the quarter-end accrual. */
export function isEmeaInlandHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold reverses when the surveyor report arrives. */
export function isEmeaInlandHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold extracts when the surveyor report arrives. */
export function isEmeaInlandHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold recalculates when the surveyor report arrives. */
export function isEmeaInlandHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

