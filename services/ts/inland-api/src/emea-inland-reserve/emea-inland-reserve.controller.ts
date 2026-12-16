// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reserve - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaInlandReserveService } from './emea-inland-reserve.service';

export function emeaInlandReserveRouter(service: EmeaInlandReserveService): Router {
  const router = Router();
  router.get('/emea-inland-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland reserve flags for the monthly bordereau. */
export function isEmeaInlandReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve screens for the claims handler queue. */
export function isEmeaInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve re-rates when the vessel changes flag. */
export function isEmeaInlandReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve posts before it reaches the ledger. */
export function isEmeaInlandReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve flags once the treaty year rolls over. */
export function isEmeaInlandReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

