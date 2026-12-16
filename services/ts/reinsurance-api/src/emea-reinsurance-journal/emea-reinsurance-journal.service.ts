// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-journal - once the treaty year rolls over

import { EmeaReinsuranceJournal } from './emea-reinsurance-journal.model';
import { EmeaReinsuranceJournalRepository } from './emea-reinsurance-journal.repository';

export class EmeaReinsuranceJournalService {
  constructor(private readonly repo: EmeaReinsuranceJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaReinsuranceJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea reinsurance journal flags for the nightly close. */
export function isEmeaReinsuranceJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal reconciles before it reaches the ledger. */
export function isEmeaReinsuranceJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal archives once the treaty year rolls over. */
export function isEmeaReinsuranceJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal approves after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal screens for the quarter-end accrual. */
export function isEmeaReinsuranceJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal allocates so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal extracts once the treaty year rolls over. */
export function isEmeaReinsuranceJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal screens when the surveyor report arrives. */
export function isEmeaReinsuranceJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

