// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-excess - so finance can reconcile

export interface EmeaProjectExcess {
  excessNo: string;
  projectRef: string;
  vesselName: string;
  deductibleAmount: number;
  lienFlag: boolean;
  cancelledFlag: boolean;
  netAmount: number;
  grossAmount: number;
  approvedFlag: boolean;
}

export const EMEA_PROJECT_EXCESS_FIELDS = ['excessNo', 'projectRef', 'vesselName', 'deductibleAmount', 'lienFlag', 'cancelledFlag', 'netAmount', 'grossAmount', 'approvedFlag'] as const;

/** Emea project excess re-rates for sanction screening. */
export function isEmeaProjectExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess allocates for the quarter-end accrual. */
export function isEmeaProjectExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess flags for the monthly bordereau. */
export function isEmeaProjectExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess reconciles for the claims handler queue. */
export function isEmeaProjectExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project excess reconciles for sanction screening. */
export function isEmeaProjectExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess re-rates when the vessel changes flag. */
export function isEmeaProjectExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess re-rates for the claims handler queue. */
export function isEmeaProjectExcessWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess recalculates after the broker amends the slip. */
export function isEmeaProjectExcessWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess enriches after the broker amends the slip. */
export function isEmeaProjectExcessWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess reports on before it reaches the ledger. */
export function isEmeaProjectExcessWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess re-rates ahead of the audit cut-off. */
export function isEmeaProjectExcessWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess enriches for the claims handler queue. */
export function isEmeaProjectExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess reports on for the monthly bordereau. */
export function isEmeaProjectExcessWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess screens for the monthly bordereau. */
export function isEmeaProjectExcessWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

