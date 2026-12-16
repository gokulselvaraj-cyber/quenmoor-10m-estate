// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-salvage - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { MarineSalvageService } from './marine-salvage.service';

export function marineSalvageRouter(service: MarineSalvageService): Router {
  const router = Router();
  router.get('/marine-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine salvage reverses for the quarter-end accrual. */
export function isMarineSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage approves when the surveyor report arrives. */
export function isMarineSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage re-rates once the treaty year rolls over. */
export function isMarineSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage validates for the quarter-end accrual. */
export function isMarineSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

