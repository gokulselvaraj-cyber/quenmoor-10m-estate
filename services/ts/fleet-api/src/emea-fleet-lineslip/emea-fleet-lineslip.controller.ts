// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-lineslip - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaFleetLineslipService } from './emea-fleet-lineslip.service';

export function emeaFleetLineslipRouter(service: EmeaFleetLineslipService): Router {
  const router = Router();
  router.get('/emea-fleet-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet lineslip posts for the quarter-end accrual. */
export function isEmeaFleetLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip recalculates before it reaches the ledger. */
export function isEmeaFleetLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip posts ahead of the audit cut-off. */
export function isEmeaFleetLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip archives for the monthly bordereau. */
export function isEmeaFleetLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip screens before it reaches the ledger. */
export function isEmeaFleetLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags when the surveyor report arrives. */
export function isEmeaFleetLineslipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags when the vessel changes flag. */
export function isEmeaFleetLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

