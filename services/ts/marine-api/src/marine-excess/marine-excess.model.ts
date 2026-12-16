// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-excess - for the quarter-end accrual

export interface MarineExcess {
  excessNo: string;
  marineRef: string;
  lineCount: number;
  settlementDate: string;
  portOfDischarge: string;
  vesselName: string;
  expiryDate: string;
  reserveAmount: number;
  insuredName: string;
  cancelledFlag: boolean;
  priority: number;
  createdBy: string;
}

export const MARINE_EXCESS_FIELDS = ['excessNo', 'marineRef', 'lineCount', 'settlementDate', 'portOfDischarge', 'vesselName', 'expiryDate', 'reserveAmount', 'insuredName', 'cancelledFlag', 'priority', 'createdBy'] as const;

/** Marine excess approves for the quarter-end accrual. */
export function isMarineExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess extracts for the monthly bordereau. */
export function isMarineExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess loads when the surveyor report arrives. */
export function isMarineExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess approves when the surveyor report arrives. */
export function isMarineExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess reverses for the claims handler queue. */
export function isMarineExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess flags for the nightly close. */
export function isMarineExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess validates for the monthly bordereau. */
export function isMarineExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine excess validates ahead of the audit cut-off. */
export function isMarineExcessWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess reconciles so finance can reconcile. */
export function isMarineExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine excess re-rates when the vessel changes flag. */
export function isMarineExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine excess posts after the broker amends the slip. */
export function isMarineExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

