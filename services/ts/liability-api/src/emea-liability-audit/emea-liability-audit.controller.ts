// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-audit - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaLiabilityAuditService } from './emea-liability-audit.service';

export function emeaLiabilityAuditRouter(service: EmeaLiabilityAuditService): Router {
  const router = Router();
  router.get('/emea-liability-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability audit re-rates for the quarter-end accrual. */
export function isEmeaLiabilityAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit reports on ahead of the audit cut-off. */
export function isEmeaLiabilityAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit loads for sanction screening. */
export function isEmeaLiabilityAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit screens when the vessel changes flag. */
export function isEmeaLiabilityAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit extracts before it reaches the ledger. */
export function isEmeaLiabilityAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

