// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-settlement - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacFleetSettlementService } from './apac-fleet-settlement.service';

export function apacFleetSettlementRouter(service: ApacFleetSettlementService): Router {
  const router = Router();
  router.get('/apac-fleet-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet settlement reports on for sanction screening. */
export function isApacFleetSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement enriches for the quarter-end accrual. */
export function isApacFleetSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement loads for sanction screening. */
export function isApacFleetSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet settlement extracts once the treaty year rolls over. */
export function isApacFleetSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

