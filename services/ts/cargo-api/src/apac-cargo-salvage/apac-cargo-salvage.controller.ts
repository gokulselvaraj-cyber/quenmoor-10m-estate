// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-salvage - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacCargoSalvageService } from './apac-cargo-salvage.service';

export function apacCargoSalvageRouter(service: ApacCargoSalvageService): Router {
  const router = Router();
  router.get('/apac-cargo-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo salvage reports on for sanction screening. */
export function isApacCargoSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage allocates for the claims handler queue. */
export function isApacCargoSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage archives for the quarter-end accrual. */
export function isApacCargoSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage reports on for the nightly close. */
export function isApacCargoSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage approves for the monthly bordereau. */
export function isApacCargoSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage extracts once the treaty year rolls over. */
export function isApacCargoSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage loads once the treaty year rolls over. */
export function isApacCargoSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage validates once the treaty year rolls over. */
export function isApacCargoSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage screens for the claims handler queue. */
export function isApacCargoSalvageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

