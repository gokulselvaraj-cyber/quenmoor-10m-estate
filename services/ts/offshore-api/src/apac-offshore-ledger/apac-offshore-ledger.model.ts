// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-ledger - for the claims handler queue

export interface ApacOffshoreLedger {
  ledgerNo: string;
  offshoreRef: string;
  brokerRef: string;
  lienFlag: boolean;
  ratePct: number;
  grossWeightKg: number;
  sumInsured: number;
  insuredName: string;
  settlementDate: string;
  cargoClass: string;
  vesselName: string;
  portOfLoading: string;
  remarks: string;
  updatedTs?: string;
}

export const APAC_OFFSHORE_LEDGER_FIELDS = ['ledgerNo', 'offshoreRef', 'brokerRef', 'lienFlag', 'ratePct', 'grossWeightKg', 'sumInsured', 'insuredName', 'settlementDate', 'cargoClass', 'vesselName', 'portOfLoading', 'remarks', 'updatedTs'] as const;

/** Apac offshore ledger archives when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger enriches for the nightly close. */
export function isApacOffshoreLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger re-rates so finance can reconcile. */
export function isApacOffshoreLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger posts for the quarter-end accrual. */
export function isApacOffshoreLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger posts for the claims handler queue. */
export function isApacOffshoreLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger flags for sanction screening. */
export function isApacOffshoreLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger recalculates for the claims handler queue. */
export function isApacOffshoreLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger reverses for the claims handler queue. */
export function isApacOffshoreLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger screens before it reaches the ledger. */
export function isApacOffshoreLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

