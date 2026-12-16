// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-ledger - for sanction screening

export interface ApacStorageLedger {
  ledgerNo: string;
  storageRef: string;
  settlementDate: string;
  ratePct: number;
  contactEmail: string;
  deductibleAmount: number;
  grossWeightKg: number;
  treatyRef: string;
  taxAmount: number;
  sumInsured: number;
  updatedTs?: string;
  perilCode: string;
  netAmount: number;
}

export const APAC_STORAGE_LEDGER_FIELDS = ['ledgerNo', 'storageRef', 'settlementDate', 'ratePct', 'contactEmail', 'deductibleAmount', 'grossWeightKg', 'treatyRef', 'taxAmount', 'sumInsured', 'updatedTs', 'perilCode', 'netAmount'] as const;

/** Apac storage ledger loads for sanction screening. */
export function isApacStorageLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger enriches for the monthly bordereau. */
export function isApacStorageLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage ledger extracts for sanction screening. */
export function isApacStorageLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger posts for the nightly close. */
export function isApacStorageLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger screens for sanction screening. */
export function isApacStorageLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger allocates for the claims handler queue. */
export function isApacStorageLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger recalculates for sanction screening. */
export function isApacStorageLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger archives once the treaty year rolls over. */
export function isApacStorageLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage ledger re-rates before it reaches the ledger. */
export function isApacStorageLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage ledger posts for sanction screening. */
export function isApacStorageLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger flags for the quarter-end accrual. */
export function isApacStorageLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger archives so finance can reconcile. */
export function isApacStorageLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage ledger screens when the surveyor report arrives. */
export function isApacStorageLedgerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

