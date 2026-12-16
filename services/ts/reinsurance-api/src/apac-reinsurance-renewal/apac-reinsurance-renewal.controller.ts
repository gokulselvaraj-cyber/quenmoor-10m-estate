// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-renewal - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacReinsuranceRenewalService } from './apac-reinsurance-renewal.service';

export function apacReinsuranceRenewalRouter(service: ApacReinsuranceRenewalService): Router {
  const router = Router();
  router.get('/apac-reinsurance-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance renewal archives for the monthly bordereau. */
export function isApacReinsuranceRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal enriches once the treaty year rolls over. */
export function isApacReinsuranceRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reports on for the nightly close. */
export function isApacReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal allocates ahead of the audit cut-off. */
export function isApacReinsuranceRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal reconciles for the quarter-end accrual. */
export function isApacReinsuranceRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance renewal flags for the monthly bordereau. */
export function isApacReinsuranceRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

