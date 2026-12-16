// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-journal - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaInlandJournalService } from './emea-inland-journal.service';

export function emeaInlandJournalRouter(service: EmeaInlandJournalService): Router {
  const router = Router();
  router.get('/emea-inland-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland journal re-rates ahead of the audit cut-off. */
export function isEmeaInlandJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal reports on when the vessel changes flag. */
export function isEmeaInlandJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal allocates when the vessel changes flag. */
export function isEmeaInlandJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal reports on for the quarter-end accrual. */
export function isEmeaInlandJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

