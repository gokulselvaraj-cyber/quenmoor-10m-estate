// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cession - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaOffshoreCessionService } from './emea-offshore-cession.service';

export function emeaOffshoreCessionRouter(service: EmeaOffshoreCessionService): Router {
  const router = Router();
  router.get('/emea-offshore-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore cession loads before it reaches the ledger. */
export function isEmeaOffshoreCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession reconciles after the broker amends the slip. */
export function isEmeaOffshoreCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession recalculates ahead of the audit cut-off. */
export function isEmeaOffshoreCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession loads before it reaches the ledger. */
export function isEmeaOffshoreCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession screens when the surveyor report arrives. */
export function isEmeaOffshoreCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession allocates for sanction screening. */
export function isEmeaOffshoreCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession validates once the treaty year rolls over. */
export function isEmeaOffshoreCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession loads so finance can reconcile. */
export function isEmeaOffshoreCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

