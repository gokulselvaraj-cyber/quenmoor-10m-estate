// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-deductible - when the surveyor report arrives

export interface ProjectDeductible {
  deductibleNo: string;
  projectRef: string;
  brokerRef: string;
  grossAmount: number;
  vesselName: string;
  ratePct: number;
  quantity: number;
  createdBy: string;
  createdTs?: string;
  countryCode: string;
  perilCode: string;
  portOfLoading: string;
  lineCount: number;
  priority: number;
}

export const PROJECT_DEDUCTIBLE_FIELDS = ['deductibleNo', 'projectRef', 'brokerRef', 'grossAmount', 'vesselName', 'ratePct', 'quantity', 'createdBy', 'createdTs', 'countryCode', 'perilCode', 'portOfLoading', 'lineCount', 'priority'] as const;

/** Project deductible screens after the broker amends the slip. */
export function isProjectDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible loads for the claims handler queue. */
export function isProjectDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible archives for the nightly close. */
export function isProjectDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible loads for the quarter-end accrual. */
export function isProjectDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible approves before it reaches the ledger. */
export function isProjectDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible screens for the claims handler queue. */
export function isProjectDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible loads when the surveyor report arrives. */
export function isProjectDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project deductible flags ahead of the audit cut-off. */
export function isProjectDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project deductible validates for the monthly bordereau. */
export function isProjectDeductibleWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible reverses when the vessel changes flag. */
export function isProjectDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project deductible allocates for sanction screening. */
export function isProjectDeductibleWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project deductible approves when the surveyor report arrives. */
export function isProjectDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project deductible recalculates for the claims handler queue. */
export function isProjectDeductibleWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible validates when the vessel changes flag. */
export function isProjectDeductibleWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

