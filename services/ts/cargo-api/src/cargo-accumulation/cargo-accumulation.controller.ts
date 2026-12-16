// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-accumulation - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { CargoAccumulationService } from './cargo-accumulation.service';

export function cargoAccumulationRouter(service: CargoAccumulationService): Router {
  const router = Router();
  router.get('/cargo-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo accumulation reverses for the quarter-end accrual. */
export function isCargoAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation extracts before it reaches the ledger. */
export function isCargoAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo accumulation extracts for the claims handler queue. */
export function isCargoAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

