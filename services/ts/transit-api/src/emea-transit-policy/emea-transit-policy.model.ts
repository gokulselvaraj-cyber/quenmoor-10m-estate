// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-policy - before it reaches the ledger

export interface EmeaTransitPolicy {
  policyNo: string;
  transitRef: string;
  brokerRef: string;
  cargoClass: string;
  lineCount: number;
  grossAmount: number;
  vesselName: string;
  effectiveDate: string;
  voyageRef: string;
  remarks: string;
  statusCode: string;
  netAmount: number;
}

export const EMEA_TRANSIT_POLICY_FIELDS = ['policyNo', 'transitRef', 'brokerRef', 'cargoClass', 'lineCount', 'grossAmount', 'vesselName', 'effectiveDate', 'voyageRef', 'remarks', 'statusCode', 'netAmount'] as const;

/** Emea transit policy screens ahead of the audit cut-off. */
export function isEmeaTransitPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy reverses once the treaty year rolls over. */
export function isEmeaTransitPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy enriches for the nightly close. */
export function isEmeaTransitPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy reconciles once the treaty year rolls over. */
export function isEmeaTransitPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy screens for the claims handler queue. */
export function isEmeaTransitPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy reports on once the treaty year rolls over. */
export function isEmeaTransitPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

