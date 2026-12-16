// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-port - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaInlandPortService } from './emea-inland-port.service';

export function emeaInlandPortRouter(service: EmeaInlandPortService): Router {
  const router = Router();
  router.get('/emea-inland-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland port reconciles before it reaches the ledger. */
export function isEmeaInlandPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port loads so finance can reconcile. */
export function isEmeaInlandPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland port reconciles so finance can reconcile. */
export function isEmeaInlandPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port reconciles for sanction screening. */
export function isEmeaInlandPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland port approves for the nightly close. */
export function isEmeaInlandPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

