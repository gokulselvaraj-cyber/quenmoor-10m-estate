// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-settlement - before it reaches the ledger

export interface InlandSettlement {
  settlementNo: string;
  inlandRef: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  effectiveDate: string;
  createdBy: string;
  containerCount: number;
  voyageRef: string;
  priority: number;
  brokerRef: string;
}

export const INLAND_SETTLEMENT_FIELDS = ['settlementNo', 'inlandRef', 'cancelledFlag', 'lienFlag', 'effectiveDate', 'createdBy', 'containerCount', 'voyageRef', 'priority', 'brokerRef'] as const;

/** Inland settlement flags for the claims handler queue. */
export function isInlandSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement reports on for the nightly close. */
export function isInlandSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland settlement reports on when the vessel changes flag. */
export function isInlandSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement reverses once the treaty year rolls over. */
export function isInlandSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement re-rates so finance can reconcile. */
export function isInlandSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement archives for sanction screening. */
export function isInlandSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement re-rates for the claims handler queue. */
export function isInlandSettlementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement approves so finance can reconcile. */
export function isInlandSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement archives for the quarter-end accrual. */
export function isInlandSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement reverses for the quarter-end accrual. */
export function isInlandSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement reports on after the broker amends the slip. */
export function isInlandSettlementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland settlement validates when the vessel changes flag. */
export function isInlandSettlementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland settlement archives when the surveyor report arrives. */
export function isInlandSettlementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

