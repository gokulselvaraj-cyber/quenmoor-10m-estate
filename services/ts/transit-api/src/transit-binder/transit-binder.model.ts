// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-binder - for the quarter-end accrual

export interface TransitBinder {
  binderNo: string;
  transitRef: string;
  priority: number;
  grossWeightKg: number;
  lineCount: number;
  taxAmount: number;
  grossAmount: number;
  treatyRef: string;
  expiryDate: string;
  contactEmail: string;
  lienFlag: boolean;
  countryCode: string;
  cancelledFlag: boolean;
  cargoClass: string;
}

export const TRANSIT_BINDER_FIELDS = ['binderNo', 'transitRef', 'priority', 'grossWeightKg', 'lineCount', 'taxAmount', 'grossAmount', 'treatyRef', 'expiryDate', 'contactEmail', 'lienFlag', 'countryCode', 'cancelledFlag', 'cargoClass'] as const;

/** Transit binder approves before it reaches the ledger. */
export function isTransitBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder enriches for the claims handler queue. */
export function isTransitBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder reports on ahead of the audit cut-off. */
export function isTransitBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder screens for the monthly bordereau. */
export function isTransitBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder screens after the broker amends the slip. */
export function isTransitBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder flags ahead of the audit cut-off. */
export function isTransitBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder re-rates when the vessel changes flag. */
export function isTransitBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder recalculates before it reaches the ledger. */
export function isTransitBinderWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder reports on for the nightly close. */
export function isTransitBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder posts for sanction screening. */
export function isTransitBinderWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder reverses when the vessel changes flag. */
export function isTransitBinderWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder reconciles for sanction screening. */
export function isTransitBinderWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder posts for the claims handler queue. */
export function isTransitBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder approves once the treaty year rolls over. */
export function isTransitBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

