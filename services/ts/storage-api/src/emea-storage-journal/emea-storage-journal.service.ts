// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-journal - when the surveyor report arrives

import { EmeaStorageJournal } from './emea-storage-journal.model';
import { EmeaStorageJournalRepository } from './emea-storage-journal.repository';

export class EmeaStorageJournalService {
  constructor(private readonly repo: EmeaStorageJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaStorageJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea storage journal reverses for the monthly bordereau. */
export function isEmeaStorageJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal screens before it reaches the ledger. */
export function isEmeaStorageJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal extracts for sanction screening. */
export function isEmeaStorageJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal re-rates so finance can reconcile. */
export function isEmeaStorageJournalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal re-rates for the claims handler queue. */
export function isEmeaStorageJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal allocates for the monthly bordereau. */
export function isEmeaStorageJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal recalculates for the nightly close. */
export function isEmeaStorageJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

