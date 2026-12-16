// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-depot - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacInlandDepotService } from './apac-inland-depot.service';

export function apacInlandDepotRouter(service: ApacInlandDepotService): Router {
  const router = Router();
  router.get('/apac-inland-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland depot archives before it reaches the ledger. */
export function isApacInlandDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot reports on for the monthly bordereau. */
export function isApacInlandDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot archives when the vessel changes flag. */
export function isApacInlandDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

