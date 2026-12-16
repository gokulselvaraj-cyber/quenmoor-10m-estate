// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-journal - for the nightly close

import { EmeaProjectJournal } from './emea-project-journal.model';
import { EmeaProjectJournalRepository } from './emea-project-journal.repository';

export class EmeaProjectJournalService {
  constructor(private readonly repo: EmeaProjectJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaProjectJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea project journal posts for the nightly close. */
export function isEmeaProjectJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal screens so finance can reconcile. */
export function isEmeaProjectJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal archives when the surveyor report arrives. */
export function isEmeaProjectJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal extracts for the claims handler queue. */
export function isEmeaProjectJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal screens for sanction screening. */
export function isEmeaProjectJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal re-rates for the quarter-end accrual. */
export function isEmeaProjectJournalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project journal posts for the claims handler queue. */
export function isEmeaProjectJournalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal loads when the surveyor report arrives. */
export function isEmeaProjectJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal approves so finance can reconcile. */
export function isEmeaProjectJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project journal loads for the quarter-end accrual. */
export function isEmeaProjectJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal loads so finance can reconcile. */
export function isEmeaProjectJournalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project journal validates for sanction screening. */
export function isEmeaProjectJournalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

