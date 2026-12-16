// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-voyage - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ProjectVoyageService } from './project-voyage.service';

export function projectVoyageRouter(service: ProjectVoyageService): Router {
  const router = Router();
  router.get('/project-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project voyage approves so finance can reconcile. */
export function isProjectVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage archives after the broker amends the slip. */
export function isProjectVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage approves ahead of the audit cut-off. */
export function isProjectVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage approves once the treaty year rolls over. */
export function isProjectVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage approves for the monthly bordereau. */
export function isProjectVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage posts so finance can reconcile. */
export function isProjectVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage reverses once the treaty year rolls over. */
export function isProjectVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

