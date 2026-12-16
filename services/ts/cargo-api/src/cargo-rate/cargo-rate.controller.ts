// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-rate - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { CargoRateService } from './cargo-rate.service';

export function cargoRateRouter(service: CargoRateService): Router {
  const router = Router();
  router.get('/cargo-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo rate archives when the surveyor report arrives. */
export function isCargoRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate validates before it reaches the ledger. */
export function isCargoRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate recalculates when the vessel changes flag. */
export function isCargoRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate validates for the claims handler queue. */
export function isCargoRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

