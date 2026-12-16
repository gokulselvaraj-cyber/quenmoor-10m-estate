// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-reserve - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacCargoReserveService } from './apac-cargo-reserve.service';

export function apacCargoReserveRouter(service: ApacCargoReserveService): Router {
  const router = Router();
  router.get('/apac-cargo-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo reserve validates so finance can reconcile. */
export function isApacCargoReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reverses ahead of the audit cut-off. */
export function isApacCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reverses when the surveyor report arrives. */
export function isApacCargoReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve recalculates for sanction screening. */
export function isApacCargoReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

