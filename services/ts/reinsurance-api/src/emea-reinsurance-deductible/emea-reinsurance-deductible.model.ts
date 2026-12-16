// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-deductible - for the claims handler queue

export interface EmeaReinsuranceDeductible {
  deductibleNo: string;
  reinsuranceRef: string;
  statusCode: string;
  vesselName: string;
  perilCode: string;
  updatedTs?: string;
  contactEmail: string;
  lineCount: number;
  portOfLoading: string;
}

export const EMEA_REINSURANCE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'reinsuranceRef', 'statusCode', 'vesselName', 'perilCode', 'updatedTs', 'contactEmail', 'lineCount', 'portOfLoading'] as const;

/** Emea reinsurance deductible reconciles for the claims handler queue. */
export function isEmeaReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reports on for the monthly bordereau. */
export function isEmeaReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reconciles after the broker amends the slip. */
export function isEmeaReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible re-rates after the broker amends the slip. */
export function isEmeaReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible re-rates when the vessel changes flag. */
export function isEmeaReinsuranceDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reconciles for the nightly close. */
export function isEmeaReinsuranceDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

