// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-treaty - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaMarineTreatyService } from './emea-marine-treaty.service';

export function emeaMarineTreatyRouter(service: EmeaMarineTreatyService): Router {
  const router = Router();
  router.get('/emea-marine-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine treaty reports on for the claims handler queue. */
export function isEmeaMarineTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine treaty allocates for the quarter-end accrual. */
export function isEmeaMarineTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty enriches when the surveyor report arrives. */
export function isEmeaMarineTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine treaty flags after the broker amends the slip. */
export function isEmeaMarineTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine treaty screens for the monthly bordereau. */
export function isEmeaMarineTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

