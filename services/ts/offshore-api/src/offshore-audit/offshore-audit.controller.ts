// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-audit - for sanction screening

import { Router, Request, Response } from 'express';
import { OffshoreAuditService } from './offshore-audit.service';

export function offshoreAuditRouter(service: OffshoreAuditService): Router {
  const router = Router();
  router.get('/offshore-audit/:auditNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.auditNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore audit extracts when the surveyor report arrives. */
export function isOffshoreAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit approves for the claims handler queue. */
export function isOffshoreAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit reconciles for sanction screening. */
export function isOffshoreAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore audit reverses ahead of the audit cut-off. */
export function isOffshoreAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore audit reverses when the vessel changes flag. */
export function isOffshoreAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore audit archives once the treaty year rolls over. */
export function isOffshoreAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit reconciles for the claims handler queue. */
export function isOffshoreAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

