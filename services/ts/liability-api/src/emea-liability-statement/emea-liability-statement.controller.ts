// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-statement - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaLiabilityStatementService } from './emea-liability-statement.service';

export function emeaLiabilityStatementRouter(service: EmeaLiabilityStatementService): Router {
  const router = Router();
  router.get('/emea-liability-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability statement loads for the claims handler queue. */
export function isEmeaLiabilityStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement screens after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement allocates ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement flags for the nightly close. */
export function isEmeaLiabilityStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement validates after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

