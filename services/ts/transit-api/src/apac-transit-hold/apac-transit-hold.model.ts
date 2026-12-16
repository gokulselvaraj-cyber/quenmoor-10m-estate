// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-hold - for the claims handler queue

export interface ApacTransitHold {
  holdNo: string;
  transitRef: string;
  approvedFlag: boolean;
  quantity: number;
  reserveAmount: number;
  contactEmail: string;
  grossAmount: number;
  countryCode: string;
  createdBy: string;
  deductibleAmount: number;
  effectiveDate: string;
  ratePct: number;
  lienFlag: boolean;
  containerCount: number;
}

export const APAC_TRANSIT_HOLD_FIELDS = ['holdNo', 'transitRef', 'approvedFlag', 'quantity', 'reserveAmount', 'contactEmail', 'grossAmount', 'countryCode', 'createdBy', 'deductibleAmount', 'effectiveDate', 'ratePct', 'lienFlag', 'containerCount'] as const;

/** Apac transit hold approves for sanction screening. */
export function isApacTransitHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold archives ahead of the audit cut-off. */
export function isApacTransitHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold screens before it reaches the ledger. */
export function isApacTransitHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit hold reverses when the vessel changes flag. */
export function isApacTransitHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit hold allocates ahead of the audit cut-off. */
export function isApacTransitHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit hold recalculates after the broker amends the slip. */
export function isApacTransitHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit hold validates for the quarter-end accrual. */
export function isApacTransitHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

