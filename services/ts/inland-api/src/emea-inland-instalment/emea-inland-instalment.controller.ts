// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-instalment - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaInlandInstalmentService } from './emea-inland-instalment.service';

export function emeaInlandInstalmentRouter(service: EmeaInlandInstalmentService): Router {
  const router = Router();
  router.get('/emea-inland-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland instalment reports on when the vessel changes flag. */
export function isEmeaInlandInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland instalment flags for the quarter-end accrual. */
export function isEmeaInlandInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland instalment flags ahead of the audit cut-off. */
export function isEmeaInlandInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

