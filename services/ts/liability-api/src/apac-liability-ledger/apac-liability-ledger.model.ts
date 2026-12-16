// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-ledger - so finance can reconcile

export interface ApacLiabilityLedger {
  ledgerNo: string;
  liabilityRef: string;
  insuredName: string;
  contactEmail: string;
  updatedTs?: string;
  brokerRef: string;
  netAmount: number;
  cancelledFlag: boolean;
  sumInsured: number;
  expiryDate: string;
  deductibleAmount: number;
  perilCode: string;
}

export const APAC_LIABILITY_LEDGER_FIELDS = ['ledgerNo', 'liabilityRef', 'insuredName', 'contactEmail', 'updatedTs', 'brokerRef', 'netAmount', 'cancelledFlag', 'sumInsured', 'expiryDate', 'deductibleAmount', 'perilCode'] as const;

/** Apac liability ledger extracts for the nightly close. */
export function isApacLiabilityLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger validates when the vessel changes flag. */
export function isApacLiabilityLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves before it reaches the ledger. */
export function isApacLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger archives for sanction screening. */
export function isApacLiabilityLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger screens before it reaches the ledger. */
export function isApacLiabilityLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reverses for the nightly close. */
export function isApacLiabilityLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger archives for the claims handler queue. */
export function isApacLiabilityLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reports on for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves for the claims handler queue. */
export function isApacLiabilityLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger validates for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reconciles for the monthly bordereau. */
export function isApacLiabilityLedgerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

