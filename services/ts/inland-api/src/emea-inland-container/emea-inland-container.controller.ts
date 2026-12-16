// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-container - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaInlandContainerService } from './emea-inland-container.service';

export function emeaInlandContainerRouter(service: EmeaInlandContainerService): Router {
  const router = Router();
  router.get('/emea-inland-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland container recalculates for the nightly close. */
export function isEmeaInlandContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container validates for the nightly close. */
export function isEmeaInlandContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container flags before it reaches the ledger. */
export function isEmeaInlandContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container approves ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

