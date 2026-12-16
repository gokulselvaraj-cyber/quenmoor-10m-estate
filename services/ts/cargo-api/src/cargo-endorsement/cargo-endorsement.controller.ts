// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-endorsement - for sanction screening

import { Router, Request, Response } from 'express';
import { CargoEndorsementService } from './cargo-endorsement.service';

export function cargoEndorsementRouter(service: CargoEndorsementService): Router {
  const router = Router();
  router.get('/cargo-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo endorsement flags once the treaty year rolls over. */
export function isCargoEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo endorsement recalculates after the broker amends the slip. */
export function isCargoEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo endorsement validates for the monthly bordereau. */
export function isCargoEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo endorsement reverses after the broker amends the slip. */
export function isCargoEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

