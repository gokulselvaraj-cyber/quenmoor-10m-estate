// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaMarineEndorsementService } from './emea-marine-endorsement.service';

export function emeaMarineEndorsementRouter(service: EmeaMarineEndorsementService): Router {
  const router = Router();
  router.get('/emea-marine-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine endorsement recalculates for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement posts for the nightly close. */
export function isEmeaMarineEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reconciles for the nightly close. */
export function isEmeaMarineEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement posts ahead of the audit cut-off. */
export function isEmeaMarineEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement archives for sanction screening. */
export function isEmeaMarineEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

