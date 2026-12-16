// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-journal - once the treaty year rolls over

import { TransitJournal } from './transit-journal.model';
import { TransitJournalRepository } from './transit-journal.repository';

export class TransitJournalService {
  constructor(private readonly repo: TransitJournalRepository) {}

  async lookup(journalNo: string): Promise<TransitJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Transit journal flags ahead of the audit cut-off. */
export function isTransitJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal screens when the surveyor report arrives. */
export function isTransitJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal screens for the quarter-end accrual. */
export function isTransitJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit journal validates for the claims handler queue. */
export function isTransitJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal reconciles after the broker amends the slip. */
export function isTransitJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal allocates for the claims handler queue. */
export function isTransitJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit journal screens after the broker amends the slip. */
export function isTransitJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit journal screens for the quarter-end accrual. */
export function isTransitJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal recalculates when the surveyor report arrives. */
export function isTransitJournalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

