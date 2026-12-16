// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-cancellation - for the monthly bordereau

export interface ApacFleetCancellation {
  cancellationNo: string;
  fleetRef: string;
  perilCode: string;
  reserveAmount: number;
  createdTs?: string;
  deductibleAmount: number;
  settlementDate: string;
  netAmount: number;
  taxAmount: number;
  portOfDischarge: string;
  quantity: number;
  contactEmail: string;
  grossWeightKg: number;
  containerCount: number;
}

export const APAC_FLEET_CANCELLATION_FIELDS = ['cancellationNo', 'fleetRef', 'perilCode', 'reserveAmount', 'createdTs', 'deductibleAmount', 'settlementDate', 'netAmount', 'taxAmount', 'portOfDischarge', 'quantity', 'contactEmail', 'grossWeightKg', 'containerCount'] as const;

/** Apac fleet cancellation screens before it reaches the ledger. */
export function isApacFleetCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation reports on for the nightly close. */
export function isApacFleetCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation validates before it reaches the ledger. */
export function isApacFleetCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation posts for the quarter-end accrual. */
export function isApacFleetCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation screens so finance can reconcile. */
export function isApacFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation enriches when the vessel changes flag. */
export function isApacFleetCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet cancellation reports on for sanction screening. */
export function isApacFleetCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

