// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-journal - when the surveyor report arrives

import { EmeaTransitJournal } from './emea-transit-journal.model';
import { EmeaTransitJournalRepository } from './emea-transit-journal.repository';

export class EmeaTransitJournalService {
  constructor(private readonly repo: EmeaTransitJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaTransitJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea transit journal recalculates ahead of the audit cut-off. */
export function isEmeaTransitJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit journal allocates ahead of the audit cut-off. */
export function isEmeaTransitJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal recalculates for the claims handler queue. */
export function isEmeaTransitJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal recalculates before it reaches the ledger. */
export function isEmeaTransitJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit journal reverses for the quarter-end accrual. */
export function isEmeaTransitJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal loads for the monthly bordereau. */
export function isEmeaTransitJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit journal reports on for the monthly bordereau. */
export function isEmeaTransitJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

