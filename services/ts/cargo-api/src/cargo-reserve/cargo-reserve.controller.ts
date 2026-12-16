// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reserve - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { CargoReserveService } from './cargo-reserve.service';

export function cargoReserveRouter(service: CargoReserveService): Router {
  const router = Router();
  router.get('/cargo-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo reserve reverses when the vessel changes flag. */
export function isCargoReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve re-rates for the nightly close. */
export function isCargoReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reserve enriches ahead of the audit cut-off. */
export function isCargoReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

