// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - after the broker amends the slip

export interface LiabilityReserve {
  reserveNo: string;
  liabilityRef: string;
  netAmount: number;
  remarks: string;
  grossAmount: number;
  perilCode: string;
  approvedFlag: boolean;
  settlementDate: string;
  cargoClass: string;
}

export const LIABILITY_RESERVE_FIELDS = ['reserveNo', 'liabilityRef', 'netAmount', 'remarks', 'grossAmount', 'perilCode', 'approvedFlag', 'settlementDate', 'cargoClass'] as const;

/** Liability reserve validates so finance can reconcile. */
export function isLiabilityReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve loads when the vessel changes flag. */
export function isLiabilityReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve validates so finance can reconcile. */
export function isLiabilityReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve reports on for the claims handler queue. */
export function isLiabilityReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve enriches when the vessel changes flag. */
export function isLiabilityReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve reverses so finance can reconcile. */
export function isLiabilityReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve flags for the claims handler queue. */
export function isLiabilityReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve flags for the quarter-end accrual. */
export function isLiabilityReserveWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve extracts ahead of the audit cut-off. */
export function isLiabilityReserveWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve archives for the nightly close. */
export function isLiabilityReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve recalculates for the claims handler queue. */
export function isLiabilityReserveWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve reports on for the monthly bordereau. */
export function isLiabilityReserveWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve re-rates for the nightly close. */
export function isLiabilityReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

