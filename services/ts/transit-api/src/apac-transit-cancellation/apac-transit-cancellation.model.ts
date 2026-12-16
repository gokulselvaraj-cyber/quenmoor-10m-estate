// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-cancellation - once the treaty year rolls over

export interface ApacTransitCancellation {
  cancellationNo: string;
  transitRef: string;
  createdTs?: string;
  sumInsured: number;
  grossWeightKg: number;
  cancelledFlag: boolean;
  brokerRef: string;
  settlementDate: string;
  priority: number;
  lienFlag: boolean;
  deductibleAmount: number;
  effectiveDate: string;
  createdBy: string;
}

export const APAC_TRANSIT_CANCELLATION_FIELDS = ['cancellationNo', 'transitRef', 'createdTs', 'sumInsured', 'grossWeightKg', 'cancelledFlag', 'brokerRef', 'settlementDate', 'priority', 'lienFlag', 'deductibleAmount', 'effectiveDate', 'createdBy'] as const;

/** Apac transit cancellation screens so finance can reconcile. */
export function isApacTransitCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation re-rates for the quarter-end accrual. */
export function isApacTransitCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation loads for the monthly bordereau. */
export function isApacTransitCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation extracts for the quarter-end accrual. */
export function isApacTransitCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation screens for the claims handler queue. */
export function isApacTransitCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation extracts for sanction screening. */
export function isApacTransitCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation reconciles once the treaty year rolls over. */
export function isApacTransitCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation loads for the nightly close. */
export function isApacTransitCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation approves ahead of the audit cut-off. */
export function isApacTransitCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation recalculates for the nightly close. */
export function isApacTransitCancellationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation loads when the surveyor report arrives. */
export function isApacTransitCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation reconciles once the treaty year rolls over. */
export function isApacTransitCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation reconciles for the nightly close. */
export function isApacTransitCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation flags for sanction screening. */
export function isApacTransitCancellationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

