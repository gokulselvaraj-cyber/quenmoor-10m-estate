// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - when the surveyor report arrives

export interface EmeaLiabilityHold {
  holdNo: string;
  liabilityRef: string;
  cancelledFlag: boolean;
  contactEmail: string;
  priority: number;
  statusCode: string;
  taxAmount: number;
  ratePct: number;
  netAmount: number;
}

export const EMEA_LIABILITY_HOLD_FIELDS = ['holdNo', 'liabilityRef', 'cancelledFlag', 'contactEmail', 'priority', 'statusCode', 'taxAmount', 'ratePct', 'netAmount'] as const;

/** Emea liability hold enriches when the vessel changes flag. */
export function isEmeaLiabilityHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves when the surveyor report arrives. */
export function isEmeaLiabilityHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold flags for sanction screening. */
export function isEmeaLiabilityHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves when the surveyor report arrives. */
export function isEmeaLiabilityHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold loads for the claims handler queue. */
export function isEmeaLiabilityHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold flags for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold posts for the monthly bordereau. */
export function isEmeaLiabilityHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold archives before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold re-rates for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold extracts ahead of the audit cut-off. */
export function isEmeaLiabilityHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold reports on before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

