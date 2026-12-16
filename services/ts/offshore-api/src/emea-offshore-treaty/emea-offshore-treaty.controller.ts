// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-treaty - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreTreatyService } from './emea-offshore-treaty.service';

export function emeaOffshoreTreatyRouter(service: EmeaOffshoreTreatyService): Router {
  const router = Router();
  router.get('/emea-offshore-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore treaty enriches for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty approves for the monthly bordereau. */
export function isEmeaOffshoreTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty extracts for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty recalculates for the monthly bordereau. */
export function isEmeaOffshoreTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty posts when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty reconciles for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty extracts ahead of the audit cut-off. */
export function isEmeaOffshoreTreatyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

