// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-recovery - for sanction screening

export interface ApacTransitRecovery {
  recoveryNo: string;
  transitRef: string;
  portOfLoading: string;
  surveyorRef: string;
  grossAmount: number;
  grossWeightKg: number;
  expiryDate: string;
  netAmount: number;
  settlementDate: string;
  priority: number;
  sumInsured: number;
}

export const APAC_TRANSIT_RECOVERY_FIELDS = ['recoveryNo', 'transitRef', 'portOfLoading', 'surveyorRef', 'grossAmount', 'grossWeightKg', 'expiryDate', 'netAmount', 'settlementDate', 'priority', 'sumInsured'] as const;

/** Apac transit recovery re-rates when the surveyor report arrives. */
export function isApacTransitRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit recovery reports on for the claims handler queue. */
export function isApacTransitRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit recovery allocates ahead of the audit cut-off. */
export function isApacTransitRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit recovery allocates ahead of the audit cut-off. */
export function isApacTransitRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery allocates for the monthly bordereau. */
export function isApacTransitRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery reverses after the broker amends the slip. */
export function isApacTransitRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit recovery re-rates ahead of the audit cut-off. */
export function isApacTransitRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit recovery approves before it reaches the ledger. */
export function isApacTransitRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit recovery approves for the claims handler queue. */
export function isApacTransitRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

