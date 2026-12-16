// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-insured - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaOffshoreInsuredService } from './emea-offshore-insured.service';

export function emeaOffshoreInsuredRouter(service: EmeaOffshoreInsuredService): Router {
  const router = Router();
  router.get('/emea-offshore-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore insured reports on ahead of the audit cut-off. */
export function isEmeaOffshoreInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured screens for the claims handler queue. */
export function isEmeaOffshoreInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore insured enriches for the quarter-end accrual. */
export function isEmeaOffshoreInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured allocates so finance can reconcile. */
export function isEmeaOffshoreInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

