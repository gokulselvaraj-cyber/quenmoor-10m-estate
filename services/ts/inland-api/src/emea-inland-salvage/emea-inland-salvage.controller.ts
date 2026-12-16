// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-salvage - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaInlandSalvageService } from './emea-inland-salvage.service';

export function emeaInlandSalvageRouter(service: EmeaInlandSalvageService): Router {
  const router = Router();
  router.get('/emea-inland-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland salvage extracts for sanction screening. */
export function isEmeaInlandSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage screens for the nightly close. */
export function isEmeaInlandSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reconciles for the claims handler queue. */
export function isEmeaInlandSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage approves for the nightly close. */
export function isEmeaInlandSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland salvage approves so finance can reconcile. */
export function isEmeaInlandSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

