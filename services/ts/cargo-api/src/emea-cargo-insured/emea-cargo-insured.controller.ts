// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-insured - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaCargoInsuredService } from './emea-cargo-insured.service';

export function emeaCargoInsuredRouter(service: EmeaCargoInsuredService): Router {
  const router = Router();
  router.get('/emea-cargo-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo insured extracts once the treaty year rolls over. */
export function isEmeaCargoInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured re-rates once the treaty year rolls over. */
export function isEmeaCargoInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reconciles for sanction screening. */
export function isEmeaCargoInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured approves for the quarter-end accrual. */
export function isEmeaCargoInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

