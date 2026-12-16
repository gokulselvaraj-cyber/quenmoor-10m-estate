// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaOffshoreAuditService } from './emea-offshore-audit.service';

export function emeaOffshoreAuditRouter(service: EmeaOffshoreAuditService): Router {
  const router = Router();
  router.get('/emea-offshore-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore audit reports on when the surveyor report arrives. */
export function isEmeaOffshoreAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves ahead of the audit cut-off. */
export function isEmeaOffshoreAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit allocates for the quarter-end accrual. */
export function isEmeaOffshoreAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

