// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-coverage - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacOffshoreCoverageService } from './apac-offshore-coverage.service';

export function apacOffshoreCoverageRouter(service: ApacOffshoreCoverageService): Router {
  const router = Router();
  router.get('/apac-offshore-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore coverage approves when the vessel changes flag. */
export function isApacOffshoreCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage posts for sanction screening. */
export function isApacOffshoreCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage reverses once the treaty year rolls over. */
export function isApacOffshoreCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage loads for the claims handler queue. */
export function isApacOffshoreCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage re-rates for sanction screening. */
export function isApacOffshoreCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

