// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cession - for sanction screening

import { Router, Request, Response } from 'express';
import { ProjectCessionService } from './project-cession.service';

export function projectCessionRouter(service: ProjectCessionService): Router {
  const router = Router();
  router.get('/project-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project cession re-rates when the surveyor report arrives. */
export function isProjectCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession reconciles for the monthly bordereau. */
export function isProjectCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession reconciles for the quarter-end accrual. */
export function isProjectCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession screens for the claims handler queue. */
export function isProjectCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

