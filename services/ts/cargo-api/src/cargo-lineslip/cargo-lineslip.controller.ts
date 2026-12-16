// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-lineslip - for the nightly close

import { Router, Request, Response } from 'express';
import { CargoLineslipService } from './cargo-lineslip.service';

export function cargoLineslipRouter(service: CargoLineslipService): Router {
  const router = Router();
  router.get('/cargo-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo lineslip reverses once the treaty year rolls over. */
export function isCargoLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip posts for the nightly close. */
export function isCargoLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip flags ahead of the audit cut-off. */
export function isCargoLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip validates before it reaches the ledger. */
export function isCargoLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip reverses when the vessel changes flag. */
export function isCargoLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

