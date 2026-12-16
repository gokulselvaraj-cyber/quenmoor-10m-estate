// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-journal - for the nightly close

import { ApacReinsuranceJournal } from './apac-reinsurance-journal.model';
import { ApacReinsuranceJournalRepository } from './apac-reinsurance-journal.repository';

export class ApacReinsuranceJournalService {
  constructor(private readonly repo: ApacReinsuranceJournalRepository) {}

  async lookup(journalNo: string): Promise<ApacReinsuranceJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Apac reinsurance journal posts for sanction screening. */
export function isApacReinsuranceJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reconciles for the quarter-end accrual. */
export function isApacReinsuranceJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal allocates for the nightly close. */
export function isApacReinsuranceJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reports on so finance can reconcile. */
export function isApacReinsuranceJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reverses for the claims handler queue. */
export function isApacReinsuranceJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal loads after the broker amends the slip. */
export function isApacReinsuranceJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal enriches when the vessel changes flag. */
export function isApacReinsuranceJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal flags so finance can reconcile. */
export function isApacReinsuranceJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance journal reverses for the monthly bordereau. */
export function isApacReinsuranceJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

