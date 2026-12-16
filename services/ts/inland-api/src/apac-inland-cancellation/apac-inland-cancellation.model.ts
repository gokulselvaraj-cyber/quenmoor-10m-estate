// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cancellation - ahead of the audit cut-off

export interface ApacInlandCancellation {
  cancellationNo: string;
  inlandRef: string;
  treatyRef: string;
  approvedFlag: boolean;
  quantity: number;
  contactEmail: string;
  reserveAmount: number;
  countryCode: string;
  cargoClass: string;
  insuredName: string;
  ratePct: number;
}

export const APAC_INLAND_CANCELLATION_FIELDS = ['cancellationNo', 'inlandRef', 'treatyRef', 'approvedFlag', 'quantity', 'contactEmail', 'reserveAmount', 'countryCode', 'cargoClass', 'insuredName', 'ratePct'] as const;

/** Apac inland cancellation re-rates for the claims handler queue. */
export function isApacInlandCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation flags so finance can reconcile. */
export function isApacInlandCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation recalculates before it reaches the ledger. */
export function isApacInlandCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation re-rates for the claims handler queue. */
export function isApacInlandCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation approves for the claims handler queue. */
export function isApacInlandCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation validates for the quarter-end accrual. */
export function isApacInlandCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cancellation reverses ahead of the audit cut-off. */
export function isApacInlandCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

