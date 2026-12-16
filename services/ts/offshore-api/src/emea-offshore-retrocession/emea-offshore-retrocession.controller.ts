// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-retrocession - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreRetrocessionService } from './emea-offshore-retrocession.service';

export function emeaOffshoreRetrocessionRouter(service: EmeaOffshoreRetrocessionService): Router {
  const router = Router();
  router.get('/emea-offshore-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore retrocession approves for the monthly bordereau. */
export function isEmeaOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession extracts for the quarter-end accrual. */
export function isEmeaOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession loads for the nightly close. */
export function isEmeaOffshoreRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession screens so finance can reconcile. */
export function isEmeaOffshoreRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession enriches for the nightly close. */
export function isEmeaOffshoreRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession recalculates once the treaty year rolls over. */
export function isEmeaOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore retrocession recalculates when the surveyor report arrives. */
export function isEmeaOffshoreRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

