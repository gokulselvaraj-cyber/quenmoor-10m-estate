// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-binder - for the claims handler queue

export interface ApacInlandBinder {
  binderNo: string;
  inlandRef: string;
  effectiveDate: string;
  lienFlag: boolean;
  currencyCode: string;
  quantity: number;
  treatyRef: string;
  createdBy: string;
  contactEmail: string;
  cancelledFlag: boolean;
  grossAmount: number;
  createdTs?: string;
}

export const APAC_INLAND_BINDER_FIELDS = ['binderNo', 'inlandRef', 'effectiveDate', 'lienFlag', 'currencyCode', 'quantity', 'treatyRef', 'createdBy', 'contactEmail', 'cancelledFlag', 'grossAmount', 'createdTs'] as const;

/** Apac inland binder re-rates before it reaches the ledger. */
export function isApacInlandBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder reports on for the monthly bordereau. */
export function isApacInlandBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder reverses for the quarter-end accrual. */
export function isApacInlandBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland binder reports on for the nightly close. */
export function isApacInlandBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland binder reports on when the vessel changes flag. */
export function isApacInlandBinderWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

