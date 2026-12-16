// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-port - for the claims handler queue

import { Router, Request, Response } from 'express';
import { InlandPortService } from './inland-port.service';

export function inlandPortRouter(service: InlandPortService): Router {
  const router = Router();
  router.get('/inland-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland port posts for the claims handler queue. */
export function isInlandPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port recalculates for the claims handler queue. */
export function isInlandPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland port flags for the quarter-end accrual. */
export function isInlandPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland port reports on when the surveyor report arrives. */
export function isInlandPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

