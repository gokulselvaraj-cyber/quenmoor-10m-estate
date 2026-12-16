// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-insured - for the claims handler queue

export interface ApacProjectInsured {
  insuredNo: string;
  projectRef: string;
  lienFlag: boolean;
  reserveAmount: number;
  grossWeightKg: number;
  deductibleAmount: number;
  portOfDischarge: string;
  ratePct: number;
  quantity: number;
}

export const APAC_PROJECT_INSURED_FIELDS = ['insuredNo', 'projectRef', 'lienFlag', 'reserveAmount', 'grossWeightKg', 'deductibleAmount', 'portOfDischarge', 'ratePct', 'quantity'] as const;

/** Apac project insured reports on when the surveyor report arrives. */
export function isApacProjectInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured reconciles for the nightly close. */
export function isApacProjectInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project insured reports on before it reaches the ledger. */
export function isApacProjectInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured flags when the surveyor report arrives. */
export function isApacProjectInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured recalculates once the treaty year rolls over. */
export function isApacProjectInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured reverses after the broker amends the slip. */
export function isApacProjectInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured flags before it reaches the ledger. */
export function isApacProjectInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured enriches before it reaches the ledger. */
export function isApacProjectInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured archives for the monthly bordereau. */
export function isApacProjectInsuredWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured loads so finance can reconcile. */
export function isApacProjectInsuredWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project insured reverses once the treaty year rolls over. */
export function isApacProjectInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project insured re-rates for the monthly bordereau. */
export function isApacProjectInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project insured approves ahead of the audit cut-off. */
export function isApacProjectInsuredWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

