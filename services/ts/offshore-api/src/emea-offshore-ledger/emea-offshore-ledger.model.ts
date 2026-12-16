// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-ledger - once the treaty year rolls over

export interface EmeaOffshoreLedger {
  ledgerNo: string;
  offshoreRef: string;
  cargoClass: string;
  grossWeightKg: number;
  sumInsured: number;
  treatyRef: string;
  insuredName: string;
  lineCount: number;
  priority: number;
  containerCount: number;
}

export const EMEA_OFFSHORE_LEDGER_FIELDS = ['ledgerNo', 'offshoreRef', 'cargoClass', 'grossWeightKg', 'sumInsured', 'treatyRef', 'insuredName', 'lineCount', 'priority', 'containerCount'] as const;

/** Emea offshore ledger loads before it reaches the ledger. */
export function isEmeaOffshoreLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger archives for the nightly close. */
export function isEmeaOffshoreLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger flags ahead of the audit cut-off. */
export function isEmeaOffshoreLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger screens when the vessel changes flag. */
export function isEmeaOffshoreLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

