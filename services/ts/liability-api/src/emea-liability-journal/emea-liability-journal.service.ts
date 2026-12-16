// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-journal - for the quarter-end accrual

import { EmeaLiabilityJournal } from './emea-liability-journal.model';
import { EmeaLiabilityJournalRepository } from './emea-liability-journal.repository';

export class EmeaLiabilityJournalService {
  constructor(private readonly repo: EmeaLiabilityJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaLiabilityJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea liability journal posts for the quarter-end accrual. */
export function isEmeaLiabilityJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal screens when the vessel changes flag. */
export function isEmeaLiabilityJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal validates when the vessel changes flag. */
export function isEmeaLiabilityJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal screens so finance can reconcile. */
export function isEmeaLiabilityJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal flags for sanction screening. */
export function isEmeaLiabilityJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal reconciles when the surveyor report arrives. */
export function isEmeaLiabilityJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal enriches before it reaches the ledger. */
export function isEmeaLiabilityJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal loads ahead of the audit cut-off. */
export function isEmeaLiabilityJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal flags for the nightly close. */
export function isEmeaLiabilityJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal allocates before it reaches the ledger. */
export function isEmeaLiabilityJournalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability journal reverses ahead of the audit cut-off. */
export function isEmeaLiabilityJournalWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal flags so finance can reconcile. */
export function isEmeaLiabilityJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal archives after the broker amends the slip. */
export function isEmeaLiabilityJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

