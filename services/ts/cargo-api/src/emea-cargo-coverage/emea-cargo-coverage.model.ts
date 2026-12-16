// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-coverage - before it reaches the ledger

export interface EmeaCargoCoverage {
  coverageNo: string;
  cargoRef: string;
  grossWeightKg: number;
  insuredName: string;
  ratePct: number;
  updatedTs?: string;
  createdTs?: string;
  brokerRef: string;
  lineCount: number;
  containerCount: number;
  effectiveDate: string;
  priority: number;
}

export const EMEA_CARGO_COVERAGE_FIELDS = ['coverageNo', 'cargoRef', 'grossWeightKg', 'insuredName', 'ratePct', 'updatedTs', 'createdTs', 'brokerRef', 'lineCount', 'containerCount', 'effectiveDate', 'priority'] as const;

/** Emea cargo coverage validates for the claims handler queue. */
export function isEmeaCargoCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage validates after the broker amends the slip. */
export function isEmeaCargoCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage recalculates after the broker amends the slip. */
export function isEmeaCargoCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage screens for sanction screening. */
export function isEmeaCargoCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo coverage screens for the monthly bordereau. */
export function isEmeaCargoCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

