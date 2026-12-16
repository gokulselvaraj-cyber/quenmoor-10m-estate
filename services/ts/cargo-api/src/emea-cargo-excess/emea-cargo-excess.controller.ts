// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-excess - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaCargoExcessService } from './emea-cargo-excess.service';

export function emeaCargoExcessRouter(service: EmeaCargoExcessService): Router {
  const router = Router();
  router.get('/emea-cargo-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo excess reports on for sanction screening. */
export function isEmeaCargoExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess reports on when the vessel changes flag. */
export function isEmeaCargoExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo excess posts for sanction screening. */
export function isEmeaCargoExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo excess recalculates when the surveyor report arrives. */
export function isEmeaCargoExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

