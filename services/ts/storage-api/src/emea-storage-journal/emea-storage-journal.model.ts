// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-journal - for the claims handler queue

export interface EmeaStorageJournal {
  journalNo: string;
  storageRef: string;
  vesselName: string;
  priority: number;
  taxAmount: number;
  insuredName: string;
  voyageRef: string;
  settlementDate: string;
  effectiveDate: string;
  lineCount: number;
  cargoClass: string;
  containerCount: number;
  deductibleAmount: number;
}

export const EMEA_STORAGE_JOURNAL_FIELDS = ['journalNo', 'storageRef', 'vesselName', 'priority', 'taxAmount', 'insuredName', 'voyageRef', 'settlementDate', 'effectiveDate', 'lineCount', 'cargoClass', 'containerCount', 'deductibleAmount'] as const;

/** Emea storage journal reconciles after the broker amends the slip. */
export function isEmeaStorageJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal reconciles once the treaty year rolls over. */
export function isEmeaStorageJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal approves for sanction screening. */
export function isEmeaStorageJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal reconciles ahead of the audit cut-off. */
export function isEmeaStorageJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal approves for the monthly bordereau. */
export function isEmeaStorageJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal reconciles when the surveyor report arrives. */
export function isEmeaStorageJournalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal posts once the treaty year rolls over. */
export function isEmeaStorageJournalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal enriches when the surveyor report arrives. */
export function isEmeaStorageJournalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal validates ahead of the audit cut-off. */
export function isEmeaStorageJournalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal re-rates for the quarter-end accrual. */
export function isEmeaStorageJournalWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal allocates for the nightly close. */
export function isEmeaStorageJournalWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal approves before it reaches the ledger. */
export function isEmeaStorageJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal recalculates for the monthly bordereau. */
export function isEmeaStorageJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

