// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-journal - after the broker amends the slip

import { EmeaCargoJournal } from './emea-cargo-journal.model';
import { EmeaCargoJournalRepository } from './emea-cargo-journal.repository';

export class EmeaCargoJournalService {
  constructor(private readonly repo: EmeaCargoJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaCargoJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea cargo journal flags when the surveyor report arrives. */
export function isEmeaCargoJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal flags so finance can reconcile. */
export function isEmeaCargoJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal posts once the treaty year rolls over. */
export function isEmeaCargoJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo journal re-rates for the nightly close. */
export function isEmeaCargoJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo journal reports on for the quarter-end accrual. */
export function isEmeaCargoJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo journal extracts for the monthly bordereau. */
export function isEmeaCargoJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

