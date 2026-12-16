// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-currency - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ProjectCurrencyService } from './project-currency.service';

export function projectCurrencyRouter(service: ProjectCurrencyService): Router {
  const router = Router();
  router.get('/project-currency/:currencyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.currencyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project currency archives so finance can reconcile. */
export function isProjectCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency loads when the surveyor report arrives. */
export function isProjectCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project currency reverses for the quarter-end accrual. */
export function isProjectCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

