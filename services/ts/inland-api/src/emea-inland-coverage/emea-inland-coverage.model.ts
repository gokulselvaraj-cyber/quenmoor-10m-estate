// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-coverage - after the broker amends the slip

export interface EmeaInlandCoverage {
  coverageNo: string;
  inlandRef: string;
  countryCode: string;
  taxAmount: number;
  portOfDischarge: string;
  grossWeightKg: number;
  surveyorRef: string;
  treatyRef: string;
  quantity: number;
}

export const EMEA_INLAND_COVERAGE_FIELDS = ['coverageNo', 'inlandRef', 'countryCode', 'taxAmount', 'portOfDischarge', 'grossWeightKg', 'surveyorRef', 'treatyRef', 'quantity'] as const;

/** Emea inland coverage approves when the surveyor report arrives. */
export function isEmeaInlandCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage posts before it reaches the ledger. */
export function isEmeaInlandCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage recalculates ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage re-rates when the vessel changes flag. */
export function isEmeaInlandCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage posts when the vessel changes flag. */
export function isEmeaInlandCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage approves for the monthly bordereau. */
export function isEmeaInlandCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage recalculates when the vessel changes flag. */
export function isEmeaInlandCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage reports on ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage screens ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage flags for the nightly close. */
export function isEmeaInlandCoverageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage loads for the nightly close. */
export function isEmeaInlandCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage extracts before it reaches the ledger. */
export function isEmeaInlandCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

