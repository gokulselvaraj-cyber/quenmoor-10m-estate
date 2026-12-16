// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-depot - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaLiabilityDepotService } from './emea-liability-depot.service';

export function emeaLiabilityDepotRouter(service: EmeaLiabilityDepotService): Router {
  const router = Router();
  router.get('/emea-liability-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability depot extracts for the monthly bordereau. */
export function isEmeaLiabilityDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts for the monthly bordereau. */
export function isEmeaLiabilityDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot reconciles for the quarter-end accrual. */
export function isEmeaLiabilityDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot approves for the nightly close. */
export function isEmeaLiabilityDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot approves so finance can reconcile. */
export function isEmeaLiabilityDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot screens after the broker amends the slip. */
export function isEmeaLiabilityDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot posts so finance can reconcile. */
export function isEmeaLiabilityDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot approves after the broker amends the slip. */
export function isEmeaLiabilityDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

