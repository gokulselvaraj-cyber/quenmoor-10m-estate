// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-journal - for the nightly close

import { ProjectJournal } from './project-journal.model';
import { ProjectJournalRepository } from './project-journal.repository';

export class ProjectJournalService {
  constructor(private readonly repo: ProjectJournalRepository) {}

  async lookup(journalNo: string): Promise<ProjectJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Project journal validates after the broker amends the slip. */
export function isProjectJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal re-rates for the claims handler queue. */
export function isProjectJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal recalculates for sanction screening. */
export function isProjectJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal screens for the nightly close. */
export function isProjectJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal approves for the quarter-end accrual. */
export function isProjectJournalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

