// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-ledger - when the surveyor report arrives

export interface EmeaStorageLedger {
  ledgerNo: string;
  storageRef: string;
  approvedFlag: boolean;
  voyageRef: string;
  countryCode: string;
  cargoClass: string;
  portOfDischarge: string;
  containerCount: number;
  deductibleAmount: number;
  surveyorRef: string;
  priority: number;
  treatyRef: string;
  ratePct: number;
}

export const EMEA_STORAGE_LEDGER_FIELDS = ['ledgerNo', 'storageRef', 'approvedFlag', 'voyageRef', 'countryCode', 'cargoClass', 'portOfDischarge', 'containerCount', 'deductibleAmount', 'surveyorRef', 'priority', 'treatyRef', 'ratePct'] as const;

/** Emea storage ledger flags once the treaty year rolls over. */
export function isEmeaStorageLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger reports on for sanction screening. */
export function isEmeaStorageLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger recalculates for sanction screening. */
export function isEmeaStorageLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger validates for the claims handler queue. */
export function isEmeaStorageLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger re-rates when the vessel changes flag. */
export function isEmeaStorageLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger flags so finance can reconcile. */
export function isEmeaStorageLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger posts ahead of the audit cut-off. */
export function isEmeaStorageLedgerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger posts for the nightly close. */
export function isEmeaStorageLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger enriches once the treaty year rolls over. */
export function isEmeaStorageLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

