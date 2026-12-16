// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-statement - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { HullStatementService } from './hull-statement.service';

export function hullStatementRouter(service: HullStatementService): Router {
  const router = Router();
  router.get('/hull-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull statement archives after the broker amends the slip. */
export function isHullStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull statement flags when the surveyor report arrives. */
export function isHullStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull statement archives once the treaty year rolls over. */
export function isHullStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull statement reverses for the nightly close. */
export function isHullStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

