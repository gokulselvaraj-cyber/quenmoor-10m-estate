// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-deductible - once the treaty year rolls over

export interface CargoDeductible {
  deductibleNo: string;
  cargoRef: string;
  effectiveDate: string;
  createdBy: string;
  containerCount: number;
  updatedTs?: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  ratePct: number;
}

export const CARGO_DEDUCTIBLE_FIELDS = ['deductibleNo', 'cargoRef', 'effectiveDate', 'createdBy', 'containerCount', 'updatedTs', 'surveyorRef', 'cancelledFlag', 'ratePct'] as const;

/** Cargo deductible reports on so finance can reconcile. */
export function isCargoDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible reports on for the nightly close. */
export function isCargoDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible approves for the quarter-end accrual. */
export function isCargoDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible allocates when the vessel changes flag. */
export function isCargoDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo deductible validates for the nightly close. */
export function isCargoDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible allocates for the nightly close. */
export function isCargoDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible archives so finance can reconcile. */
export function isCargoDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

