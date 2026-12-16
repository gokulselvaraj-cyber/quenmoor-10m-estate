// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-instalment - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { InlandInstalmentService } from './inland-instalment.service';

export function inlandInstalmentRouter(service: InlandInstalmentService): Router {
  const router = Router();
  router.get('/inland-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland instalment reconciles so finance can reconcile. */
export function isInlandInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment reports on for sanction screening. */
export function isInlandInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment flags for the claims handler queue. */
export function isInlandInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment reports on once the treaty year rolls over. */
export function isInlandInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

