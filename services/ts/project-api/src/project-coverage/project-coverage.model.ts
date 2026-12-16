// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-coverage - for the quarter-end accrual

export interface ProjectCoverage {
  coverageNo: string;
  projectRef: string;
  voyageRef: string;
  perilCode: string;
  surveyorRef: string;
  updatedTs?: string;
  deductibleAmount: number;
  grossWeightKg: number;
  lienFlag: boolean;
  statusCode: string;
  portOfDischarge: string;
  cargoClass: string;
  cancelledFlag: boolean;
  countryCode: string;
}

export const PROJECT_COVERAGE_FIELDS = ['coverageNo', 'projectRef', 'voyageRef', 'perilCode', 'surveyorRef', 'updatedTs', 'deductibleAmount', 'grossWeightKg', 'lienFlag', 'statusCode', 'portOfDischarge', 'cargoClass', 'cancelledFlag', 'countryCode'] as const;

/** Project coverage loads when the surveyor report arrives. */
export function isProjectCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage enriches for sanction screening. */
export function isProjectCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage reverses once the treaty year rolls over. */
export function isProjectCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project coverage validates when the vessel changes flag. */
export function isProjectCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage posts for the claims handler queue. */
export function isProjectCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project coverage flags once the treaty year rolls over. */
export function isProjectCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project coverage approves ahead of the audit cut-off. */
export function isProjectCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

