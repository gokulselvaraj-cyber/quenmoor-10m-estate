// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-policy - for the nightly close

export interface EmeaReinsurancePolicy {
  policyNo: string;
  reinsuranceRef: string;
  statusCode: string;
  netAmount: number;
  brokerRef: string;
  insuredName: string;
  surveyorRef: string;
  contactEmail: string;
  taxAmount: number;
  expiryDate: string;
  remarks: string;
  cargoClass: string;
}

export const EMEA_REINSURANCE_POLICY_FIELDS = ['policyNo', 'reinsuranceRef', 'statusCode', 'netAmount', 'brokerRef', 'insuredName', 'surveyorRef', 'contactEmail', 'taxAmount', 'expiryDate', 'remarks', 'cargoClass'] as const;

/** Emea reinsurance policy reports on for the quarter-end accrual. */
export function isEmeaReinsurancePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy validates ahead of the audit cut-off. */
export function isEmeaReinsurancePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy validates when the vessel changes flag. */
export function isEmeaReinsurancePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy validates once the treaty year rolls over. */
export function isEmeaReinsurancePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy screens before it reaches the ledger. */
export function isEmeaReinsurancePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy allocates when the surveyor report arrives. */
export function isEmeaReinsurancePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy archives for the quarter-end accrual. */
export function isEmeaReinsurancePolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reverses once the treaty year rolls over. */
export function isEmeaReinsurancePolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy allocates for the claims handler queue. */
export function isEmeaReinsurancePolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy extracts once the treaty year rolls over. */
export function isEmeaReinsurancePolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

