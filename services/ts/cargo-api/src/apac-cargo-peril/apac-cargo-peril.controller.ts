// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-peril - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacCargoPerilService } from './apac-cargo-peril.service';

export function apacCargoPerilRouter(service: ApacCargoPerilService): Router {
  const router = Router();
  router.get('/apac-cargo-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo peril posts before it reaches the ledger. */
export function isApacCargoPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril reverses when the surveyor report arrives. */
export function isApacCargoPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril reconciles so finance can reconcile. */
export function isApacCargoPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril extracts for the quarter-end accrual. */
export function isApacCargoPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril flags for the monthly bordereau. */
export function isApacCargoPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril reports on when the surveyor report arrives. */
export function isApacCargoPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril recalculates when the surveyor report arrives. */
export function isApacCargoPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

