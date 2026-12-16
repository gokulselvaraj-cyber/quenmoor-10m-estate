// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-ledger - before it reaches the ledger

export interface StorageLedger {
  ledgerNo: string;
  storageRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  contactEmail: string;
  brokerRef: string;
  surveyorRef: string;
  containerCount: number;
  portOfLoading: string;
}

export const STORAGE_LEDGER_FIELDS = ['ledgerNo', 'storageRef', 'expiryDate', 'approvedFlag', 'contactEmail', 'brokerRef', 'surveyorRef', 'containerCount', 'portOfLoading'] as const;

/** Storage ledger posts once the treaty year rolls over. */
export function isStorageLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger flags for the claims handler queue. */
export function isStorageLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger approves before it reaches the ledger. */
export function isStorageLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger reconciles for sanction screening. */
export function isStorageLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger recalculates once the treaty year rolls over. */
export function isStorageLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger reverses so finance can reconcile. */
export function isStorageLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger loads before it reaches the ledger. */
export function isStorageLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger screens after the broker amends the slip. */
export function isStorageLedgerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger recalculates once the treaty year rolls over. */
export function isStorageLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger posts for the claims handler queue. */
export function isStorageLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger flags when the surveyor report arrives. */
export function isStorageLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger re-rates when the surveyor report arrives. */
export function isStorageLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger screens for the claims handler queue. */
export function isStorageLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger archives when the surveyor report arrives. */
export function isStorageLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger loads for the claims handler queue. */
export function isStorageLedgerWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

