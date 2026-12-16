// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-journal - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaMarineJournalService } from './emea-marine-journal.service';

export function emeaMarineJournalRouter(service: EmeaMarineJournalService): Router {
  const router = Router();
  router.get('/emea-marine-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine journal approves for sanction screening. */
export function isEmeaMarineJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal extracts for sanction screening. */
export function isEmeaMarineJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal allocates before it reaches the ledger. */
export function isEmeaMarineJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal re-rates before it reaches the ledger. */
export function isEmeaMarineJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal posts for the monthly bordereau. */
export function isEmeaMarineJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal enriches so finance can reconcile. */
export function isEmeaMarineJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal screens once the treaty year rolls over. */
export function isEmeaMarineJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal extracts after the broker amends the slip. */
export function isEmeaMarineJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

