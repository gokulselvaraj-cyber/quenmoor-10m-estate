// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-coverage - when the vessel changes flag

export interface EmeaLiabilityCoverage {
  coverageNo: string;
  liabilityRef: string;
  deductibleAmount: number;
  contactEmail: string;
  approvedFlag: boolean;
  netAmount: number;
  createdTs?: string;
  vesselName: string;
  grossWeightKg: number;
  lienFlag: boolean;
}

export const EMEA_LIABILITY_COVERAGE_FIELDS = ['coverageNo', 'liabilityRef', 'deductibleAmount', 'contactEmail', 'approvedFlag', 'netAmount', 'createdTs', 'vesselName', 'grossWeightKg', 'lienFlag'] as const;

/** Emea liability coverage recalculates after the broker amends the slip. */
export function isEmeaLiabilityCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage reports on once the treaty year rolls over. */
export function isEmeaLiabilityCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage validates for the monthly bordereau. */
export function isEmeaLiabilityCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage screens once the treaty year rolls over. */
export function isEmeaLiabilityCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability coverage recalculates before it reaches the ledger. */
export function isEmeaLiabilityCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

