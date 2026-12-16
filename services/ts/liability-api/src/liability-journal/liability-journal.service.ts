// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-journal - for sanction screening

import { LiabilityJournal } from './liability-journal.model';
import { LiabilityJournalRepository } from './liability-journal.repository';

export class LiabilityJournalService {
  constructor(private readonly repo: LiabilityJournalRepository) {}

  async lookup(journalNo: string): Promise<LiabilityJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Liability journal flags for the claims handler queue. */
export function isLiabilityJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal enriches for the monthly bordereau. */
export function isLiabilityJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal loads so finance can reconcile. */
export function isLiabilityJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal posts for the monthly bordereau. */
export function isLiabilityJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal reports on ahead of the audit cut-off. */
export function isLiabilityJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal archives for the claims handler queue. */
export function isLiabilityJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal recalculates for sanction screening. */
export function isLiabilityJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal reverses for the quarter-end accrual. */
export function isLiabilityJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal enriches before it reaches the ledger. */
export function isLiabilityJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal validates when the vessel changes flag. */
export function isLiabilityJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal recalculates for the nightly close. */
export function isLiabilityJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

