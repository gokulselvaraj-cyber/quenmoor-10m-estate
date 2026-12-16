// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-journal - for the claims handler queue

import { EmeaInlandJournal } from './emea-inland-journal.model';
import { EmeaInlandJournalRepository } from './emea-inland-journal.repository';

export class EmeaInlandJournalService {
  constructor(private readonly repo: EmeaInlandJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaInlandJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea inland journal approves for the monthly bordereau. */
export function isEmeaInlandJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland journal approves once the treaty year rolls over. */
export function isEmeaInlandJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal enriches for the nightly close. */
export function isEmeaInlandJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal posts before it reaches the ledger. */
export function isEmeaInlandJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal flags for the nightly close. */
export function isEmeaInlandJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal reports on when the surveyor report arrives. */
export function isEmeaInlandJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland journal extracts when the surveyor report arrives. */
export function isEmeaInlandJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

