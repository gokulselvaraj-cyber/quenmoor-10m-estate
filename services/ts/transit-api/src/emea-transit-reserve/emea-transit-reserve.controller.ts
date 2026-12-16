// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reserve - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaTransitReserveService } from './emea-transit-reserve.service';

export function emeaTransitReserveRouter(service: EmeaTransitReserveService): Router {
  const router = Router();
  router.get('/emea-transit-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit reserve screens before it reaches the ledger. */
export function isEmeaTransitReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve loads when the surveyor report arrives. */
export function isEmeaTransitReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reserve extracts for the monthly bordereau. */
export function isEmeaTransitReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reserve screens when the vessel changes flag. */
export function isEmeaTransitReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reserve loads for the quarter-end accrual. */
export function isEmeaTransitReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

