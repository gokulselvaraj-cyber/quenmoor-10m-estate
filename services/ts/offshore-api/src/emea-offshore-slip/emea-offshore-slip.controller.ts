// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-slip - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaOffshoreSlipService } from './emea-offshore-slip.service';

export function emeaOffshoreSlipRouter(service: EmeaOffshoreSlipService): Router {
  const router = Router();
  router.get('/emea-offshore-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore slip re-rates when the surveyor report arrives. */
export function isEmeaOffshoreSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts so finance can reconcile. */
export function isEmeaOffshoreSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore slip posts when the vessel changes flag. */
export function isEmeaOffshoreSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

