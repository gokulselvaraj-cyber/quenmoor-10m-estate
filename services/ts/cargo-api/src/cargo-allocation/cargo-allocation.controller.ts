// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-allocation - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { CargoAllocationService } from './cargo-allocation.service';

export function cargoAllocationRouter(service: CargoAllocationService): Router {
  const router = Router();
  router.get('/cargo-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo allocation reverses for sanction screening. */
export function isCargoAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation extracts when the vessel changes flag. */
export function isCargoAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation loads for the nightly close. */
export function isCargoAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation reverses after the broker amends the slip. */
export function isCargoAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation reverses ahead of the audit cut-off. */
export function isCargoAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation reports on for sanction screening. */
export function isCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation reconciles ahead of the audit cut-off. */
export function isCargoAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

