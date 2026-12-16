// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-depot - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaInlandDepotService } from './emea-inland-depot.service';

export function emeaInlandDepotRouter(service: EmeaInlandDepotService): Router {
  const router = Router();
  router.get('/emea-inland-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland depot reverses for the nightly close. */
export function isEmeaInlandDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot posts for the nightly close. */
export function isEmeaInlandDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot loads for sanction screening. */
export function isEmeaInlandDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot re-rates once the treaty year rolls over. */
export function isEmeaInlandDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

