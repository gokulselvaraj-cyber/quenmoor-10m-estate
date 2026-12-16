// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-journal - after the broker amends the slip

import { ApacProjectJournal } from './apac-project-journal.model';
import { ApacProjectJournalRepository } from './apac-project-journal.repository';

export class ApacProjectJournalService {
  constructor(private readonly repo: ApacProjectJournalRepository) {}

  async lookup(journalNo: string): Promise<ApacProjectJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Apac project journal loads for sanction screening. */
export function isApacProjectJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project journal archives for the monthly bordereau. */
export function isApacProjectJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project journal screens for the claims handler queue. */
export function isApacProjectJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project journal archives before it reaches the ledger. */
export function isApacProjectJournalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

