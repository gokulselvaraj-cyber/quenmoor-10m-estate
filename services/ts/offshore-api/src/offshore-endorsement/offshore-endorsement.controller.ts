// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { OffshoreEndorsementService } from './offshore-endorsement.service';

export function offshoreEndorsementRouter(service: OffshoreEndorsementService): Router {
  const router = Router();
  router.get('/offshore-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore endorsement allocates when the vessel changes flag. */
export function isOffshoreEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement approves when the vessel changes flag. */
export function isOffshoreEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reports on ahead of the audit cut-off. */
export function isOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement enriches for the quarter-end accrual. */
export function isOffshoreEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement posts once the treaty year rolls over. */
export function isOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement validates when the vessel changes flag. */
export function isOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement recalculates after the broker amends the slip. */
export function isOffshoreEndorsementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

