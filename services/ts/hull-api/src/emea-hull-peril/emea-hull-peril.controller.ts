// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaHullPerilService } from './emea-hull-peril.service';

export function emeaHullPerilRouter(service: EmeaHullPerilService): Router {
  const router = Router();
  router.get('/emea-hull-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull peril allocates once the treaty year rolls over. */
export function isEmeaHullPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril allocates ahead of the audit cut-off. */
export function isEmeaHullPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril extracts when the vessel changes flag. */
export function isEmeaHullPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril reconciles ahead of the audit cut-off. */
export function isEmeaHullPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril posts ahead of the audit cut-off. */
export function isEmeaHullPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril loads before it reaches the ledger. */
export function isEmeaHullPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

