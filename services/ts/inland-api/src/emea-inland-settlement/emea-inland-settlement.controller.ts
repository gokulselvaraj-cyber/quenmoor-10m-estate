// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-settlement - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaInlandSettlementService } from './emea-inland-settlement.service';

export function emeaInlandSettlementRouter(service: EmeaInlandSettlementService): Router {
  const router = Router();
  router.get('/emea-inland-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland settlement reverses when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement reverses for the monthly bordereau. */
export function isEmeaInlandSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement screens once the treaty year rolls over. */
export function isEmeaInlandSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement extracts for the claims handler queue. */
export function isEmeaInlandSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

