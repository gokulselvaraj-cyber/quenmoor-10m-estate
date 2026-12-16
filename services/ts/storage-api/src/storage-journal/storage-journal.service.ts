// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-journal - after the broker amends the slip

import { StorageJournal } from './storage-journal.model';
import { StorageJournalRepository } from './storage-journal.repository';

export class StorageJournalService {
  constructor(private readonly repo: StorageJournalRepository) {}

  async lookup(journalNo: string): Promise<StorageJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Storage journal extracts once the treaty year rolls over. */
export function isStorageJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal validates so finance can reconcile. */
export function isStorageJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage journal reports on when the surveyor report arrives. */
export function isStorageJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal approves when the vessel changes flag. */
export function isStorageJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

