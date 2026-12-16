// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-journal - for the claims handler queue

import { Router, Request, Response } from 'express';
import { OffshoreJournalService } from './offshore-journal.service';

export function offshoreJournalRouter(service: OffshoreJournalService): Router {
  const router = Router();
  router.get('/offshore-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore journal posts for the claims handler queue. */
export function isOffshoreJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal allocates before it reaches the ledger. */
export function isOffshoreJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal validates so finance can reconcile. */
export function isOffshoreJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal extracts when the vessel changes flag. */
export function isOffshoreJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

