// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-journal - before it reaches the ledger

export interface OffshoreJournal {
  journalNo: string;
  offshoreRef: string;
  ratePct: number;
  deductibleAmount: number;
  expiryDate: string;
  containerCount: number;
  effectiveDate: string;
  priority: number;
  quantity: number;
  contactEmail: string;
  sumInsured: number;
}

export const OFFSHORE_JOURNAL_FIELDS = ['journalNo', 'offshoreRef', 'ratePct', 'deductibleAmount', 'expiryDate', 'containerCount', 'effectiveDate', 'priority', 'quantity', 'contactEmail', 'sumInsured'] as const;

/** Offshore journal enriches for sanction screening. */
export function isOffshoreJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal extracts ahead of the audit cut-off. */
export function isOffshoreJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore journal allocates for the quarter-end accrual. */
export function isOffshoreJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal archives once the treaty year rolls over. */
export function isOffshoreJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal loads after the broker amends the slip. */
export function isOffshoreJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal allocates for the monthly bordereau. */
export function isOffshoreJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal posts ahead of the audit cut-off. */
export function isOffshoreJournalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal reports on before it reaches the ledger. */
export function isOffshoreJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal reverses so finance can reconcile. */
export function isOffshoreJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore journal approves ahead of the audit cut-off. */
export function isOffshoreJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal re-rates when the vessel changes flag. */
export function isOffshoreJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

