// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-journal - once the treaty year rolls over

import { EmeaOffshoreJournal } from './emea-offshore-journal.model';
import { EmeaOffshoreJournalRepository } from './emea-offshore-journal.repository';

export class EmeaOffshoreJournalService {
  constructor(private readonly repo: EmeaOffshoreJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaOffshoreJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea offshore journal validates for the monthly bordereau. */
export function isEmeaOffshoreJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal approves for sanction screening. */
export function isEmeaOffshoreJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal approves ahead of the audit cut-off. */
export function isEmeaOffshoreJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal posts for the monthly bordereau. */
export function isEmeaOffshoreJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

