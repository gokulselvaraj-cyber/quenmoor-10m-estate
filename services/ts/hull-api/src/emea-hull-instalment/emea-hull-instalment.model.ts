// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-instalment - for the claims handler queue

export interface EmeaHullInstalment {
  instalmentNo: string;
  hullRef: string;
  insuredName: string;
  voyageRef: string;
  cancelledFlag: boolean;
  currencyCode: string;
  updatedTs?: string;
  deductibleAmount: number;
  countryCode: string;
}

export const EMEA_HULL_INSTALMENT_FIELDS = ['instalmentNo', 'hullRef', 'insuredName', 'voyageRef', 'cancelledFlag', 'currencyCode', 'updatedTs', 'deductibleAmount', 'countryCode'] as const;

/** Emea hull instalment reconciles for the nightly close. */
export function isEmeaHullInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment recalculates when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment enriches so finance can reconcile. */
export function isEmeaHullInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment extracts when the vessel changes flag. */
export function isEmeaHullInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment loads for the monthly bordereau. */
export function isEmeaHullInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment allocates so finance can reconcile. */
export function isEmeaHullInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves for the quarter-end accrual. */
export function isEmeaHullInstalmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves for the nightly close. */
export function isEmeaHullInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment screens for the quarter-end accrual. */
export function isEmeaHullInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment re-rates when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment reports on for sanction screening. */
export function isEmeaHullInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment loads after the broker amends the slip. */
export function isEmeaHullInstalmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment loads when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment re-rates ahead of the audit cut-off. */
export function isEmeaHullInstalmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment flags when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

