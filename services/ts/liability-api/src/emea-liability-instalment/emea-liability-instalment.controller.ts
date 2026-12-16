// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-instalment - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaLiabilityInstalmentService } from './emea-liability-instalment.service';

export function emeaLiabilityInstalmentRouter(service: EmeaLiabilityInstalmentService): Router {
  const router = Router();
  router.get('/emea-liability-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability instalment recalculates for the nightly close. */
export function isEmeaLiabilityInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment allocates for the monthly bordereau. */
export function isEmeaLiabilityInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment re-rates when the vessel changes flag. */
export function isEmeaLiabilityInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability instalment allocates for the nightly close. */
export function isEmeaLiabilityInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment posts for the claims handler queue. */
export function isEmeaLiabilityInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment loads after the broker amends the slip. */
export function isEmeaLiabilityInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

