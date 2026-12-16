// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-salvage - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacInlandSalvageService } from './apac-inland-salvage.service';

export function apacInlandSalvageRouter(service: ApacInlandSalvageService): Router {
  const router = Router();
  router.get('/apac-inland-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland salvage posts once the treaty year rolls over. */
export function isApacInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reports on for the nightly close. */
export function isApacInlandSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage flags when the vessel changes flag. */
export function isApacInlandSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage validates for the quarter-end accrual. */
export function isApacInlandSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage enriches once the treaty year rolls over. */
export function isApacInlandSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage validates ahead of the audit cut-off. */
export function isApacInlandSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage flags before it reaches the ledger. */
export function isApacInlandSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage flags when the vessel changes flag. */
export function isApacInlandSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reverses so finance can reconcile. */
export function isApacInlandSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland salvage recalculates so finance can reconcile. */
export function isApacInlandSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

