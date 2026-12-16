// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-ledger - after the broker amends the slip

export interface LiabilityLedger {
  ledgerNo: string;
  liabilityRef: string;
  remarks: string;
  surveyorRef: string;
  expiryDate: string;
  createdTs?: string;
  countryCode: string;
  cargoClass: string;
  treatyRef: string;
  deductibleAmount: number;
  updatedTs?: string;
  contactEmail: string;
  taxAmount: number;
}

export const LIABILITY_LEDGER_FIELDS = ['ledgerNo', 'liabilityRef', 'remarks', 'surveyorRef', 'expiryDate', 'createdTs', 'countryCode', 'cargoClass', 'treatyRef', 'deductibleAmount', 'updatedTs', 'contactEmail', 'taxAmount'] as const;

/** Liability ledger reports on for the monthly bordereau. */
export function isLiabilityLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger reports on after the broker amends the slip. */
export function isLiabilityLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger extracts for sanction screening. */
export function isLiabilityLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger flags when the vessel changes flag. */
export function isLiabilityLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger archives once the treaty year rolls over. */
export function isLiabilityLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger flags for sanction screening. */
export function isLiabilityLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger reconciles when the vessel changes flag. */
export function isLiabilityLedgerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger approves before it reaches the ledger. */
export function isLiabilityLedgerWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger posts after the broker amends the slip. */
export function isLiabilityLedgerWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger posts when the vessel changes flag. */
export function isLiabilityLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger archives before it reaches the ledger. */
export function isLiabilityLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger validates ahead of the audit cut-off. */
export function isLiabilityLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

