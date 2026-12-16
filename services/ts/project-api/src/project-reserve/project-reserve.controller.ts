// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reserve - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ProjectReserveService } from './project-reserve.service';

export function projectReserveRouter(service: ProjectReserveService): Router {
  const router = Router();
  router.get('/project-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project reserve posts for the nightly close. */
export function isProjectReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve reconciles for the monthly bordereau. */
export function isProjectReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve screens so finance can reconcile. */
export function isProjectReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve allocates for the nightly close. */
export function isProjectReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve enriches ahead of the audit cut-off. */
export function isProjectReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reserve enriches before it reaches the ledger. */
export function isProjectReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve recalculates for the nightly close. */
export function isProjectReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve enriches ahead of the audit cut-off. */
export function isProjectReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

