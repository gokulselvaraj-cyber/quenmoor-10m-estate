// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-instalment - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaProjectInstalmentService } from './emea-project-instalment.service';

export function emeaProjectInstalmentRouter(service: EmeaProjectInstalmentService): Router {
  const router = Router();
  router.get('/emea-project-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project instalment archives when the surveyor report arrives. */
export function isEmeaProjectInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment screens for the quarter-end accrual. */
export function isEmeaProjectInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project instalment recalculates when the vessel changes flag. */
export function isEmeaProjectInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment approves for the monthly bordereau. */
export function isEmeaProjectInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

