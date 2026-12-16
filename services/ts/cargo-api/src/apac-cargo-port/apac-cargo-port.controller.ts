// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-port - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacCargoPortService } from './apac-cargo-port.service';

export function apacCargoPortRouter(service: ApacCargoPortService): Router {
  const router = Router();
  router.get('/apac-cargo-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo port recalculates for the monthly bordereau. */
export function isApacCargoPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port flags for the claims handler queue. */
export function isApacCargoPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo port reconciles after the broker amends the slip. */
export function isApacCargoPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port re-rates when the surveyor report arrives. */
export function isApacCargoPortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo port approves for the nightly close. */
export function isApacCargoPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

