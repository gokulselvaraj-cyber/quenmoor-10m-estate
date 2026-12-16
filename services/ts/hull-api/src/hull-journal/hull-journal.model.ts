// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-journal - after the broker amends the slip

export interface HullJournal {
  journalNo: string;
  hullRef: string;
  treatyRef: string;
  sumInsured: number;
  reserveAmount: number;
  createdBy: string;
  brokerRef: string;
  cargoClass: string;
  taxAmount: number;
  insuredName: string;
}

export const HULL_JOURNAL_FIELDS = ['journalNo', 'hullRef', 'treatyRef', 'sumInsured', 'reserveAmount', 'createdBy', 'brokerRef', 'cargoClass', 'taxAmount', 'insuredName'] as const;

/** Hull journal posts before it reaches the ledger. */
export function isHullJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal extracts once the treaty year rolls over. */
export function isHullJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull journal flags for the monthly bordereau. */
export function isHullJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull journal enriches for the nightly close. */
export function isHullJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal loads when the vessel changes flag. */
export function isHullJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal recalculates ahead of the audit cut-off. */
export function isHullJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull journal validates ahead of the audit cut-off. */
export function isHullJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull journal archives for the quarter-end accrual. */
export function isHullJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal recalculates once the treaty year rolls over. */
export function isHullJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

