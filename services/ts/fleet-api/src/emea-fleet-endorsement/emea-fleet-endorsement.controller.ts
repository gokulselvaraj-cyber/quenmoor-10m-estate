// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-endorsement - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaFleetEndorsementService } from './emea-fleet-endorsement.service';

export function emeaFleetEndorsementRouter(service: EmeaFleetEndorsementService): Router {
  const router = Router();
  router.get('/emea-fleet-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet endorsement posts for the claims handler queue. */
export function isEmeaFleetEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reverses for the quarter-end accrual. */
export function isEmeaFleetEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement loads after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement approves once the treaty year rolls over. */
export function isEmeaFleetEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement recalculates so finance can reconcile. */
export function isEmeaFleetEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

