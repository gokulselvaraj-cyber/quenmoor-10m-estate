// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-settlement - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaLiabilitySettlementService } from './emea-liability-settlement.service';

export function emeaLiabilitySettlementRouter(service: EmeaLiabilitySettlementService): Router {
  const router = Router();
  router.get('/emea-liability-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability settlement flags for sanction screening. */
export function isEmeaLiabilitySettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement enriches when the surveyor report arrives. */
export function isEmeaLiabilitySettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability settlement validates for the claims handler queue. */
export function isEmeaLiabilitySettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability settlement screens so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement enriches for sanction screening. */
export function isEmeaLiabilitySettlementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability settlement extracts so finance can reconcile. */
export function isEmeaLiabilitySettlementWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

