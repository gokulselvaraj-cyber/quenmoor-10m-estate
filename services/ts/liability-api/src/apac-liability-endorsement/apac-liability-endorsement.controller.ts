// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-endorsement - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacLiabilityEndorsementService } from './apac-liability-endorsement.service';

export function apacLiabilityEndorsementRouter(service: ApacLiabilityEndorsementService): Router {
  const router = Router();
  router.get('/apac-liability-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability endorsement extracts ahead of the audit cut-off. */
export function isApacLiabilityEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement recalculates when the surveyor report arrives. */
export function isApacLiabilityEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement loads for the quarter-end accrual. */
export function isApacLiabilityEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement allocates so finance can reconcile. */
export function isApacLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement archives ahead of the audit cut-off. */
export function isApacLiabilityEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement enriches for the nightly close. */
export function isApacLiabilityEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement validates after the broker amends the slip. */
export function isApacLiabilityEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement screens ahead of the audit cut-off. */
export function isApacLiabilityEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement enriches so finance can reconcile. */
export function isApacLiabilityEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement allocates for the monthly bordereau. */
export function isApacLiabilityEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement loads when the surveyor report arrives. */
export function isApacLiabilityEndorsementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

