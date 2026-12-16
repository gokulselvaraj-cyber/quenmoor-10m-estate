// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-insured - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaInlandInsuredService } from './emea-inland-insured.service';

export function emeaInlandInsuredRouter(service: EmeaInlandInsuredService): Router {
  const router = Router();
  router.get('/emea-inland-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland insured screens for the nightly close. */
export function isEmeaInlandInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured reports on for the claims handler queue. */
export function isEmeaInlandInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured reverses when the vessel changes flag. */
export function isEmeaInlandInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured enriches for the monthly bordereau. */
export function isEmeaInlandInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured recalculates for sanction screening. */
export function isEmeaInlandInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured loads before it reaches the ledger. */
export function isEmeaInlandInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured loads before it reaches the ledger. */
export function isEmeaInlandInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured reconciles before it reaches the ledger. */
export function isEmeaInlandInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured recalculates once the treaty year rolls over. */
export function isEmeaInlandInsuredWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured validates so finance can reconcile. */
export function isEmeaInlandInsuredWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

