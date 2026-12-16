// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-retrocession - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacStorageRetrocessionService } from './apac-storage-retrocession.service';

export function apacStorageRetrocessionRouter(service: ApacStorageRetrocessionService): Router {
  const router = Router();
  router.get('/apac-storage-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage retrocession recalculates when the vessel changes flag. */
export function isApacStorageRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession recalculates after the broker amends the slip. */
export function isApacStorageRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession posts before it reaches the ledger. */
export function isApacStorageRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession screens after the broker amends the slip. */
export function isApacStorageRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession re-rates ahead of the audit cut-off. */
export function isApacStorageRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

