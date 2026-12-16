// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-hold - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaFleetHoldService } from './emea-fleet-hold.service';

export function emeaFleetHoldRouter(service: EmeaFleetHoldService): Router {
  const router = Router();
  router.get('/emea-fleet-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet hold loads ahead of the audit cut-off. */
export function isEmeaFleetHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold approves so finance can reconcile. */
export function isEmeaFleetHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold reports on for the monthly bordereau. */
export function isEmeaFleetHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold reports on so finance can reconcile. */
export function isEmeaFleetHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold flags when the surveyor report arrives. */
export function isEmeaFleetHoldWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet hold enriches so finance can reconcile. */
export function isEmeaFleetHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

