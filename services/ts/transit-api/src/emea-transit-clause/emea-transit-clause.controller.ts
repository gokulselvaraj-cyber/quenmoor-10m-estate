// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-clause - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaTransitClauseService } from './emea-transit-clause.service';

export function emeaTransitClauseRouter(service: EmeaTransitClauseService): Router {
  const router = Router();
  router.get('/emea-transit-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit clause allocates for the claims handler queue. */
export function isEmeaTransitClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause loads for the claims handler queue. */
export function isEmeaTransitClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause approves for the monthly bordereau. */
export function isEmeaTransitClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause allocates for the claims handler queue. */
export function isEmeaTransitClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause reverses for the quarter-end accrual. */
export function isEmeaTransitClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause flags so finance can reconcile. */
export function isEmeaTransitClauseWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause extracts for the monthly bordereau. */
export function isEmeaTransitClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause allocates before it reaches the ledger. */
export function isEmeaTransitClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause archives for sanction screening. */
export function isEmeaTransitClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause extracts for the nightly close. */
export function isEmeaTransitClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause enriches for sanction screening. */
export function isEmeaTransitClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause loads after the broker amends the slip. */
export function isEmeaTransitClauseWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause posts when the vessel changes flag. */
export function isEmeaTransitClauseWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause reverses for the claims handler queue. */
export function isEmeaTransitClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause reconciles for the quarter-end accrual. */
export function isEmeaTransitClauseWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

