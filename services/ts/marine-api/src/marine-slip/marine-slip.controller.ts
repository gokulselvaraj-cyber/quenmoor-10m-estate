// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-slip - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { MarineSlipService } from './marine-slip.service';

export function marineSlipRouter(service: MarineSlipService): Router {
  const router = Router();
  router.get('/marine-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine slip validates after the broker amends the slip. */
export function isMarineSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine slip validates before it reaches the ledger. */
export function isMarineSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine slip archives for the quarter-end accrual. */
export function isMarineSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

