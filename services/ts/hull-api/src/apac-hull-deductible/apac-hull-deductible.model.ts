// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-deductible - for sanction screening

export interface ApacHullDeductible {
  deductibleNo: string;
  hullRef: string;
  lienFlag: boolean;
  currencyCode: string;
  statusCode: string;
  reserveAmount: number;
  vesselName: string;
  perilCode: string;
  brokerRef: string;
  grossWeightKg: number;
}

export const APAC_HULL_DEDUCTIBLE_FIELDS = ['deductibleNo', 'hullRef', 'lienFlag', 'currencyCode', 'statusCode', 'reserveAmount', 'vesselName', 'perilCode', 'brokerRef', 'grossWeightKg'] as const;

/** Apac hull deductible reports on so finance can reconcile. */
export function isApacHullDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible posts so finance can reconcile. */
export function isApacHullDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible re-rates ahead of the audit cut-off. */
export function isApacHullDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible enriches when the surveyor report arrives. */
export function isApacHullDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible posts for the nightly close. */
export function isApacHullDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible reports on for the quarter-end accrual. */
export function isApacHullDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible screens so finance can reconcile. */
export function isApacHullDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible reports on when the surveyor report arrives. */
export function isApacHullDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible validates for sanction screening. */
export function isApacHullDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible allocates for the monthly bordereau. */
export function isApacHullDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible re-rates once the treaty year rolls over. */
export function isApacHullDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible validates once the treaty year rolls over. */
export function isApacHullDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible validates when the vessel changes flag. */
export function isApacHullDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible recalculates for the claims handler queue. */
export function isApacHullDeductibleWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

