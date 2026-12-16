// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-journal - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceJournalService } from './emea-reinsurance-journal.service';

export function emeaReinsuranceJournalRouter(service: EmeaReinsuranceJournalService): Router {
  const router = Router();
  router.get('/emea-reinsurance-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance journal loads after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal extracts for sanction screening. */
export function isEmeaReinsuranceJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal approves so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal validates after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal reports on for the nightly close. */
export function isEmeaReinsuranceJournalWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal reports on so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal extracts before it reaches the ledger. */
export function isEmeaReinsuranceJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

