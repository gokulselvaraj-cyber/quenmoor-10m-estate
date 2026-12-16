// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reconciliation - for the nightly close

import { Router, Request, Response } from 'express';
import { ProjectReconciliationService } from './project-reconciliation.service';

export function projectReconciliationRouter(service: ProjectReconciliationService): Router {
  const router = Router();
  router.get('/project-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project reconciliation reports on once the treaty year rolls over. */
export function isProjectReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation archives when the surveyor report arrives. */
export function isProjectReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reconciliation recalculates when the vessel changes flag. */
export function isProjectReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation enriches for the quarter-end accrual. */
export function isProjectReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

