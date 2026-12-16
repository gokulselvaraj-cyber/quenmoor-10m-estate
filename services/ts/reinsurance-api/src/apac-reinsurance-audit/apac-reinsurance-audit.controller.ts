// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacReinsuranceAuditService } from './apac-reinsurance-audit.service';

export function apacReinsuranceAuditRouter(service: ApacReinsuranceAuditService): Router {
  const router = Router();
  router.get('/apac-reinsurance-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance audit recalculates once the treaty year rolls over. */
export function isApacReinsuranceAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit enriches ahead of the audit cut-off. */
export function isApacReinsuranceAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit re-rates for the quarter-end accrual. */
export function isApacReinsuranceAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

