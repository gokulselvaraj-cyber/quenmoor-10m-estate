// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-journal - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaOffshoreJournalService } from './emea-offshore-journal.service';

export function emeaOffshoreJournalRouter(service: EmeaOffshoreJournalService): Router {
  const router = Router();
  router.get('/emea-offshore-journal/:journalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.journalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore journal flags once the treaty year rolls over. */
export function isEmeaOffshoreJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal extracts when the vessel changes flag. */
export function isEmeaOffshoreJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal re-rates for the claims handler queue. */
export function isEmeaOffshoreJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal allocates for the quarter-end accrual. */
export function isEmeaOffshoreJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates when the surveyor report arrives. */
export function isEmeaOffshoreJournalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal loads so finance can reconcile. */
export function isEmeaOffshoreJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal allocates for the nightly close. */
export function isEmeaOffshoreJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal flags for sanction screening. */
export function isEmeaOffshoreJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal reverses when the surveyor report arrives. */
export function isEmeaOffshoreJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal approves for the monthly bordereau. */
export function isEmeaOffshoreJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal loads when the surveyor report arrives. */
export function isEmeaOffshoreJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal enriches when the vessel changes flag. */
export function isEmeaOffshoreJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

