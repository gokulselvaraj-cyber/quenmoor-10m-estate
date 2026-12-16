// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-coverage - after the broker amends the slip

export interface ApacCargoCoverage {
  coverageNo: string;
  cargoRef: string;
  expiryDate: string;
  effectiveDate: string;
  surveyorRef: string;
  approvedFlag: boolean;
  createdBy: string;
  reserveAmount: number;
  remarks: string;
  portOfDischarge: string;
}

export const APAC_CARGO_COVERAGE_FIELDS = ['coverageNo', 'cargoRef', 'expiryDate', 'effectiveDate', 'surveyorRef', 'approvedFlag', 'createdBy', 'reserveAmount', 'remarks', 'portOfDischarge'] as const;

/** Apac cargo coverage recalculates ahead of the audit cut-off. */
export function isApacCargoCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage enriches when the vessel changes flag. */
export function isApacCargoCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage extracts when the surveyor report arrives. */
export function isApacCargoCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage archives once the treaty year rolls over. */
export function isApacCargoCoverageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage allocates before it reaches the ledger. */
export function isApacCargoCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage re-rates when the vessel changes flag. */
export function isApacCargoCoverageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

