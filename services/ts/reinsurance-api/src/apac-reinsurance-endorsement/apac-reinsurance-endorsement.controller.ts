// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacReinsuranceEndorsementService } from './apac-reinsurance-endorsement.service';

export function apacReinsuranceEndorsementRouter(service: ApacReinsuranceEndorsementService): Router {
  const router = Router();
  router.get('/apac-reinsurance-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance endorsement loads for the nightly close. */
export function isApacReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement re-rates for sanction screening. */
export function isApacReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement archives for the claims handler queue. */
export function isApacReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement posts so finance can reconcile. */
export function isApacReinsuranceEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement reverses for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement reverses before it reaches the ledger. */
export function isApacReinsuranceEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement extracts before it reaches the ledger. */
export function isApacReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement re-rates for the nightly close. */
export function isApacReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

