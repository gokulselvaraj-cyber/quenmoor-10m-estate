// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-instalment - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { CargoInstalmentService } from './cargo-instalment.service';

export function cargoInstalmentRouter(service: CargoInstalmentService): Router {
  const router = Router();
  router.get('/cargo-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo instalment approves for the monthly bordereau. */
export function isCargoInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo instalment flags for the claims handler queue. */
export function isCargoInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment recalculates for the nightly close. */
export function isCargoInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment re-rates for the monthly bordereau. */
export function isCargoInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

