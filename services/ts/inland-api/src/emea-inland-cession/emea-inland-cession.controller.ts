// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cession - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaInlandCessionService } from './emea-inland-cession.service';

export function emeaInlandCessionRouter(service: EmeaInlandCessionService): Router {
  const router = Router();
  router.get('/emea-inland-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland cession flags for sanction screening. */
export function isEmeaInlandCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession reconciles ahead of the audit cut-off. */
export function isEmeaInlandCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession archives for the nightly close. */
export function isEmeaInlandCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession re-rates before it reaches the ledger. */
export function isEmeaInlandCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession loads for sanction screening. */
export function isEmeaInlandCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

