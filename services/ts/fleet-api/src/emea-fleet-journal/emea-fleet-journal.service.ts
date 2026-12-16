// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-journal - once the treaty year rolls over

import { EmeaFleetJournal } from './emea-fleet-journal.model';
import { EmeaFleetJournalRepository } from './emea-fleet-journal.repository';

export class EmeaFleetJournalService {
  constructor(private readonly repo: EmeaFleetJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaFleetJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea fleet journal reconciles when the surveyor report arrives. */
export function isEmeaFleetJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal approves for the quarter-end accrual. */
export function isEmeaFleetJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal re-rates for the quarter-end accrual. */
export function isEmeaFleetJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal screens so finance can reconcile. */
export function isEmeaFleetJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal archives after the broker amends the slip. */
export function isEmeaFleetJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal reverses for the claims handler queue. */
export function isEmeaFleetJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet journal approves when the surveyor report arrives. */
export function isEmeaFleetJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet journal posts when the surveyor report arrives. */
export function isEmeaFleetJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet journal approves for the claims handler queue. */
export function isEmeaFleetJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

