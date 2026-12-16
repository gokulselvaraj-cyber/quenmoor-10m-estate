// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-inspection - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaBrokerInspectionService } from './emea-broker-inspection.service';

export function emeaBrokerInspectionRouter(service: EmeaBrokerInspectionService): Router {
  const router = Router();
  router.get('/emea-broker-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker inspection allocates for sanction screening. */
export function isEmeaBrokerInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection loads when the surveyor report arrives. */
export function isEmeaBrokerInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection allocates so finance can reconcile. */
export function isEmeaBrokerInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection enriches before it reaches the ledger. */
export function isEmeaBrokerInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker inspection loads when the surveyor report arrives. */
export function isEmeaBrokerInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker inspection loads before it reaches the ledger. */
export function isEmeaBrokerInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

