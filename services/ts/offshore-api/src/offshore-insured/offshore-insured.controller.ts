// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-insured - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { OffshoreInsuredService } from './offshore-insured.service';

export function offshoreInsuredRouter(service: OffshoreInsuredService): Router {
  const router = Router();
  router.get('/offshore-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore insured screens before it reaches the ledger. */
export function isOffshoreInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured extracts before it reaches the ledger. */
export function isOffshoreInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured re-rates before it reaches the ledger. */
export function isOffshoreInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured reconciles ahead of the audit cut-off. */
export function isOffshoreInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

