// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-allocation - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacInlandAllocationService } from './apac-inland-allocation.service';

export function apacInlandAllocationRouter(service: ApacInlandAllocationService): Router {
  const router = Router();
  router.get('/apac-inland-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland allocation archives for sanction screening. */
export function isApacInlandAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation re-rates after the broker amends the slip. */
export function isApacInlandAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation archives so finance can reconcile. */
export function isApacInlandAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland allocation flags once the treaty year rolls over. */
export function isApacInlandAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation archives once the treaty year rolls over. */
export function isApacInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

