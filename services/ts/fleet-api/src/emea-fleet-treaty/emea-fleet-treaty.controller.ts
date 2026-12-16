// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-treaty - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaFleetTreatyService } from './emea-fleet-treaty.service';

export function emeaFleetTreatyRouter(service: EmeaFleetTreatyService): Router {
  const router = Router();
  router.get('/emea-fleet-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet treaty screens so finance can reconcile. */
export function isEmeaFleetTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty posts for the nightly close. */
export function isEmeaFleetTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty screens ahead of the audit cut-off. */
export function isEmeaFleetTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty re-rates so finance can reconcile. */
export function isEmeaFleetTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty reverses so finance can reconcile. */
export function isEmeaFleetTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty loads for the nightly close. */
export function isEmeaFleetTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty loads before it reaches the ledger. */
export function isEmeaFleetTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty reconciles for the monthly bordereau. */
export function isEmeaFleetTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty enriches for sanction screening. */
export function isEmeaFleetTreatyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty allocates so finance can reconcile. */
export function isEmeaFleetTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

