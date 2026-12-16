// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-deductible - ahead of the audit cut-off

export interface ApacProjectDeductible {
  deductibleNo: string;
  projectRef: string;
  netAmount: number;
  perilCode: string;
  deductibleAmount: number;
  voyageRef: string;
  countryCode: string;
  createdBy: string;
  cancelledFlag: boolean;
}

export const APAC_PROJECT_DEDUCTIBLE_FIELDS = ['deductibleNo', 'projectRef', 'netAmount', 'perilCode', 'deductibleAmount', 'voyageRef', 'countryCode', 'createdBy', 'cancelledFlag'] as const;

/** Apac project deductible re-rates when the vessel changes flag. */
export function isApacProjectDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project deductible approves after the broker amends the slip. */
export function isApacProjectDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project deductible archives when the vessel changes flag. */
export function isApacProjectDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible flags when the surveyor report arrives. */
export function isApacProjectDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible validates when the surveyor report arrives. */
export function isApacProjectDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible extracts for sanction screening. */
export function isApacProjectDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project deductible approves for sanction screening. */
export function isApacProjectDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project deductible re-rates for the monthly bordereau. */
export function isApacProjectDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible approves once the treaty year rolls over. */
export function isApacProjectDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible enriches ahead of the audit cut-off. */
export function isApacProjectDeductibleWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project deductible recalculates ahead of the audit cut-off. */
export function isApacProjectDeductibleWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

