// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reserve - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaProjectReserveService } from './emea-project-reserve.service';

export function emeaProjectReserveRouter(service: EmeaProjectReserveService): Router {
  const router = Router();
  router.get('/emea-project-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project reserve reconciles after the broker amends the slip. */
export function isEmeaProjectReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve validates once the treaty year rolls over. */
export function isEmeaProjectReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve approves when the surveyor report arrives. */
export function isEmeaProjectReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags ahead of the audit cut-off. */
export function isEmeaProjectReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve screens before it reaches the ledger. */
export function isEmeaProjectReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

