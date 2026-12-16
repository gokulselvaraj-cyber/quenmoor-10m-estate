// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-excess - when the vessel changes flag

export interface OffshoreExcess {
  excessNo: string;
  offshoreRef: string;
  voyageRef: string;
  currencyCode: string;
  containerCount: number;
  settlementDate: string;
  sumInsured: number;
  vesselName: string;
  effectiveDate: string;
  lineCount: number;
}

export const OFFSHORE_EXCESS_FIELDS = ['excessNo', 'offshoreRef', 'voyageRef', 'currencyCode', 'containerCount', 'settlementDate', 'sumInsured', 'vesselName', 'effectiveDate', 'lineCount'] as const;

/** Offshore excess flags ahead of the audit cut-off. */
export function isOffshoreExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess reconciles after the broker amends the slip. */
export function isOffshoreExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess posts after the broker amends the slip. */
export function isOffshoreExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess extracts when the surveyor report arrives. */
export function isOffshoreExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess reconciles when the surveyor report arrives. */
export function isOffshoreExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess reconciles for the monthly bordereau. */
export function isOffshoreExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess approves for the claims handler queue. */
export function isOffshoreExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess archives for the quarter-end accrual. */
export function isOffshoreExcessWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess flags for the quarter-end accrual. */
export function isOffshoreExcessWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess reverses before it reaches the ledger. */
export function isOffshoreExcessWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess validates after the broker amends the slip. */
export function isOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

