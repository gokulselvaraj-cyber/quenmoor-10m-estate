// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-adjuster - for the nightly close

export interface EmeaMarineAdjuster {
  adjusterNo: string;
  marineRef: string;
  taxAmount: number;
  lineCount: number;
  sumInsured: number;
  ratePct: number;
  createdBy: string;
  settlementDate: string;
  brokerRef: string;
  cargoClass: string;
}

export const EMEA_MARINE_ADJUSTER_FIELDS = ['adjusterNo', 'marineRef', 'taxAmount', 'lineCount', 'sumInsured', 'ratePct', 'createdBy', 'settlementDate', 'brokerRef', 'cargoClass'] as const;

/** Emea marine adjuster re-rates for the claims handler queue. */
export function isEmeaMarineAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster loads for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster screens before it reaches the ledger. */
export function isEmeaMarineAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster flags for the quarter-end accrual. */
export function isEmeaMarineAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reports on once the treaty year rolls over. */
export function isEmeaMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster extracts for the monthly bordereau. */
export function isEmeaMarineAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster archives once the treaty year rolls over. */
export function isEmeaMarineAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster re-rates for the quarter-end accrual. */
export function isEmeaMarineAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster screens for the nightly close. */
export function isEmeaMarineAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster flags so finance can reconcile. */
export function isEmeaMarineAdjusterWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster enriches when the vessel changes flag. */
export function isEmeaMarineAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates for the nightly close. */
export function isEmeaMarineAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reports on for the quarter-end accrual. */
export function isEmeaMarineAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster flags when the surveyor report arrives. */
export function isEmeaMarineAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

