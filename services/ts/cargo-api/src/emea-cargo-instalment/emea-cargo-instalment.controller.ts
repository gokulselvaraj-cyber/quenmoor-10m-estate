// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaCargoInstalmentService } from './emea-cargo-instalment.service';

export function emeaCargoInstalmentRouter(service: EmeaCargoInstalmentService): Router {
  const router = Router();
  router.get('/emea-cargo-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo instalment allocates ahead of the audit cut-off. */
export function isEmeaCargoInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment recalculates for the quarter-end accrual. */
export function isEmeaCargoInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment flags for the quarter-end accrual. */
export function isEmeaCargoInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment archives for the quarter-end accrual. */
export function isEmeaCargoInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads for the nightly close. */
export function isEmeaCargoInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment loads so finance can reconcile. */
export function isEmeaCargoInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment approves when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment allocates once the treaty year rolls over. */
export function isEmeaCargoInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

