// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-audit - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { TransitAuditService } from './transit-audit.service';

export function transitAuditRouter(service: TransitAuditService): Router {
  const router = Router();
  router.get('/transit-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit audit extracts before it reaches the ledger. */
export function isTransitAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit reverses for the claims handler queue. */
export function isTransitAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit reverses for the claims handler queue. */
export function isTransitAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit extracts so finance can reconcile. */
export function isTransitAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

