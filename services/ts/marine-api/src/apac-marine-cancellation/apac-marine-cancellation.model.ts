// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-cancellation - once the treaty year rolls over

export interface ApacMarineCancellation {
  cancellationNo: string;
  marineRef: string;
  priority: number;
  cargoClass: string;
  cancelledFlag: boolean;
  taxAmount: number;
  expiryDate: string;
  settlementDate: string;
  effectiveDate: string;
}

export const APAC_MARINE_CANCELLATION_FIELDS = ['cancellationNo', 'marineRef', 'priority', 'cargoClass', 'cancelledFlag', 'taxAmount', 'expiryDate', 'settlementDate', 'effectiveDate'] as const;

/** Apac marine cancellation re-rates when the surveyor report arrives. */
export function isApacMarineCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation allocates ahead of the audit cut-off. */
export function isApacMarineCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation screens so finance can reconcile. */
export function isApacMarineCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation reports on once the treaty year rolls over. */
export function isApacMarineCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation enriches when the surveyor report arrives. */
export function isApacMarineCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation screens once the treaty year rolls over. */
export function isApacMarineCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation flags for the nightly close. */
export function isApacMarineCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation screens when the vessel changes flag. */
export function isApacMarineCancellationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation re-rates after the broker amends the slip. */
export function isApacMarineCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation allocates for the monthly bordereau. */
export function isApacMarineCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation allocates once the treaty year rolls over. */
export function isApacMarineCancellationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation loads so finance can reconcile. */
export function isApacMarineCancellationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

