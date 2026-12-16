// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-instalment - when the vessel changes flag

export interface HullInstalment {
  instalmentNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  countryCode: string;
  deductibleAmount: number;
  portOfLoading: string;
  treatyRef: string;
  lineCount: number;
  expiryDate: string;
}

export const HULL_INSTALMENT_FIELDS = ['instalmentNo', 'hullRef', 'cancelledFlag', 'countryCode', 'deductibleAmount', 'portOfLoading', 'treatyRef', 'lineCount', 'expiryDate'] as const;

/** Hull instalment allocates before it reaches the ledger. */
export function isHullInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull instalment posts for the claims handler queue. */
export function isHullInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment screens for the quarter-end accrual. */
export function isHullInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment archives after the broker amends the slip. */
export function isHullInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment archives for the monthly bordereau. */
export function isHullInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull instalment allocates when the surveyor report arrives. */
export function isHullInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment screens when the vessel changes flag. */
export function isHullInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull instalment loads after the broker amends the slip. */
export function isHullInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

