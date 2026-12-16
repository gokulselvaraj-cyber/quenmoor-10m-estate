// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-journal - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaLiabilityJournalService } from './emea-liability-journal.service';

export function emeaLiabilityJournalRouter(service: EmeaLiabilityJournalService): Router {
  const router = Router();
  router.get('/emea-liability-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability journal extracts before it reaches the ledger. */
export function isEmeaLiabilityJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal screens for sanction screening. */
export function isEmeaLiabilityJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal recalculates before it reaches the ledger. */
export function isEmeaLiabilityJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal enriches for the quarter-end accrual. */
export function isEmeaLiabilityJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal re-rates when the vessel changes flag. */
export function isEmeaLiabilityJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal loads for sanction screening. */
export function isEmeaLiabilityJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

