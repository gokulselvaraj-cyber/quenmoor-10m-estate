// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaInlandLineslipService } from './emea-inland-lineslip.service';

export function emeaInlandLineslipRouter(service: EmeaInlandLineslipService): Router {
  const router = Router();
  router.get('/emea-inland-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland lineslip reconciles once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip validates after the broker amends the slip. */
export function isEmeaInlandLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip flags before it reaches the ledger. */
export function isEmeaInlandLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip approves when the surveyor report arrives. */
export function isEmeaInlandLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip recalculates once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip enriches ahead of the audit cut-off. */
export function isEmeaInlandLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip recalculates so finance can reconcile. */
export function isEmeaInlandLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip archives after the broker amends the slip. */
export function isEmeaInlandLineslipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

