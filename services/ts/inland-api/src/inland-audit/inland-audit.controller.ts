// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-audit - so finance can reconcile

import { Router, Request, Response } from 'express';
import { InlandAuditService } from './inland-audit.service';

export function inlandAuditRouter(service: InlandAuditService): Router {
  const router = Router();
  router.get('/inland-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland audit loads for the quarter-end accrual. */
export function isInlandAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit allocates for sanction screening. */
export function isInlandAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit flags for the nightly close. */
export function isInlandAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit posts once the treaty year rolls over. */
export function isInlandAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit enriches when the surveyor report arrives. */
export function isInlandAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit archives after the broker amends the slip. */
export function isInlandAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

