// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-lineslip - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacCargoLineslipService } from './apac-cargo-lineslip.service';

export function apacCargoLineslipRouter(service: ApacCargoLineslipService): Router {
  const router = Router();
  router.get('/apac-cargo-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo lineslip posts after the broker amends the slip. */
export function isApacCargoLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip approves when the vessel changes flag. */
export function isApacCargoLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip enriches for the quarter-end accrual. */
export function isApacCargoLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip allocates so finance can reconcile. */
export function isApacCargoLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip approves when the surveyor report arrives. */
export function isApacCargoLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip re-rates when the surveyor report arrives. */
export function isApacCargoLineslipWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip recalculates before it reaches the ledger. */
export function isApacCargoLineslipWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip archives for the nightly close. */
export function isApacCargoLineslipWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip posts when the surveyor report arrives. */
export function isApacCargoLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

