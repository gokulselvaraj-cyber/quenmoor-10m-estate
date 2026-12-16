// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-deductible - when the vessel changes flag

export interface EmeaProjectDeductible {
  deductibleNo: string;
  projectRef: string;
  sumInsured: number;
  lienFlag: boolean;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  netAmount: number;
  grossAmount: number;
  portOfLoading: string;
  currencyCode: string;
  updatedTs?: string;
}

export const EMEA_PROJECT_DEDUCTIBLE_FIELDS = ['deductibleNo', 'projectRef', 'sumInsured', 'lienFlag', 'approvedFlag', 'cancelledFlag', 'netAmount', 'grossAmount', 'portOfLoading', 'currencyCode', 'updatedTs'] as const;

/** Emea project deductible extracts for the monthly bordereau. */
export function isEmeaProjectDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible screens for sanction screening. */
export function isEmeaProjectDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible enriches before it reaches the ledger. */
export function isEmeaProjectDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible extracts when the surveyor report arrives. */
export function isEmeaProjectDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible re-rates after the broker amends the slip. */
export function isEmeaProjectDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible enriches for the claims handler queue. */
export function isEmeaProjectDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible re-rates for the claims handler queue. */
export function isEmeaProjectDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible screens when the vessel changes flag. */
export function isEmeaProjectDeductibleWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project deductible reverses ahead of the audit cut-off. */
export function isEmeaProjectDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible re-rates after the broker amends the slip. */
export function isEmeaProjectDeductibleWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible archives for the nightly close. */
export function isEmeaProjectDeductibleWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible loads so finance can reconcile. */
export function isEmeaProjectDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible recalculates before it reaches the ledger. */
export function isEmeaProjectDeductibleWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project deductible reconciles when the vessel changes flag. */
export function isEmeaProjectDeductibleWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project deductible approves for the claims handler queue. */
export function isEmeaProjectDeductibleWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

