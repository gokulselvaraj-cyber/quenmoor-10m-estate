// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacProjectStatementService } from './apac-project-statement.service';

export function apacProjectStatementRouter(service: ApacProjectStatementService): Router {
  const router = Router();
  router.get('/apac-project-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project statement loads after the broker amends the slip. */
export function isApacProjectStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement posts before it reaches the ledger. */
export function isApacProjectStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement screens before it reaches the ledger. */
export function isApacProjectStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement loads for the monthly bordereau. */
export function isApacProjectStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

