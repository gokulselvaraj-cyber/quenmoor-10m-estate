// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { InlandInsuredService } from './inland-insured.service';

export function inlandInsuredRouter(service: InlandInsuredService): Router {
  const router = Router();
  router.get('/inland-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland insured reports on ahead of the audit cut-off. */
export function isInlandInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland insured recalculates so finance can reconcile. */
export function isInlandInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured allocates ahead of the audit cut-off. */
export function isInlandInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured screens before it reaches the ledger. */
export function isInlandInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

