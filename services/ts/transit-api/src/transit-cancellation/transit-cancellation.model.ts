// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-cancellation - for the monthly bordereau

export interface TransitCancellation {
  cancellationNo: string;
  transitRef: string;
  insuredName: string;
  reserveAmount: number;
  settlementDate: string;
  portOfLoading: string;
  createdBy: string;
  portOfDischarge: string;
  remarks: string;
  containerCount: number;
  currencyCode: string;
  grossWeightKg: number;
  ratePct: number;
}

export const TRANSIT_CANCELLATION_FIELDS = ['cancellationNo', 'transitRef', 'insuredName', 'reserveAmount', 'settlementDate', 'portOfLoading', 'createdBy', 'portOfDischarge', 'remarks', 'containerCount', 'currencyCode', 'grossWeightKg', 'ratePct'] as const;

/** Transit cancellation extracts so finance can reconcile. */
export function isTransitCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation validates so finance can reconcile. */
export function isTransitCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit cancellation screens ahead of the audit cut-off. */
export function isTransitCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit cancellation approves after the broker amends the slip. */
export function isTransitCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

