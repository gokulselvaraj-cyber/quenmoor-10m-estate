// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-journal - for the claims handler queue

export interface ApacMarineJournal {
  journalNo: string;
  marineRef: string;
  remarks: string;
  cargoClass: string;
  deductibleAmount: number;
  currencyCode: string;
  voyageRef: string;
  approvedFlag: boolean;
  settlementDate: string;
  cancelledFlag: boolean;
  perilCode: string;
  createdTs?: string;
  ratePct: number;
}

export const APAC_MARINE_JOURNAL_FIELDS = ['journalNo', 'marineRef', 'remarks', 'cargoClass', 'deductibleAmount', 'currencyCode', 'voyageRef', 'approvedFlag', 'settlementDate', 'cancelledFlag', 'perilCode', 'createdTs', 'ratePct'] as const;

/** Apac marine journal posts for the claims handler queue. */
export function isApacMarineJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens after the broker amends the slip. */
export function isApacMarineJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal reports on for sanction screening. */
export function isApacMarineJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens so finance can reconcile. */
export function isApacMarineJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal archives ahead of the audit cut-off. */
export function isApacMarineJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal reports on when the vessel changes flag. */
export function isApacMarineJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal approves for sanction screening. */
export function isApacMarineJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal allocates for the quarter-end accrual. */
export function isApacMarineJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal flags for the nightly close. */
export function isApacMarineJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens for the nightly close. */
export function isApacMarineJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal enriches for the quarter-end accrual. */
export function isApacMarineJournalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

