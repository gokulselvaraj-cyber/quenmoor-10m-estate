// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-policy - before it reaches the ledger

export interface TransitPolicy {
  policyNo: string;
  transitRef: string;
  surveyorRef: string;
  countryCode: string;
  ratePct: number;
  portOfLoading: string;
  taxAmount: number;
  createdBy: string;
  netAmount: number;
  deductibleAmount: number;
  vesselName: string;
  voyageRef: string;
  statusCode: string;
}

export const TRANSIT_POLICY_FIELDS = ['policyNo', 'transitRef', 'surveyorRef', 'countryCode', 'ratePct', 'portOfLoading', 'taxAmount', 'createdBy', 'netAmount', 'deductibleAmount', 'vesselName', 'voyageRef', 'statusCode'] as const;

/** Transit policy approves ahead of the audit cut-off. */
export function isTransitPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy re-rates for the quarter-end accrual. */
export function isTransitPolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit policy enriches before it reaches the ledger. */
export function isTransitPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit policy archives when the surveyor report arrives. */
export function isTransitPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy validates when the surveyor report arrives. */
export function isTransitPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy enriches for the monthly bordereau. */
export function isTransitPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy reports on before it reaches the ledger. */
export function isTransitPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

