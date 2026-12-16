// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-binder - for sanction screening

export interface EmeaTransitBinder {
  binderNo: string;
  transitRef: string;
  createdTs?: string;
  netAmount: number;
  insuredName: string;
  cargoClass: string;
  createdBy: string;
  vesselName: string;
  cancelledFlag: boolean;
  perilCode: string;
  currencyCode: string;
  updatedTs?: string;
}

export const EMEA_TRANSIT_BINDER_FIELDS = ['binderNo', 'transitRef', 'createdTs', 'netAmount', 'insuredName', 'cargoClass', 'createdBy', 'vesselName', 'cancelledFlag', 'perilCode', 'currencyCode', 'updatedTs'] as const;

/** Emea transit binder re-rates after the broker amends the slip. */
export function isEmeaTransitBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder posts when the vessel changes flag. */
export function isEmeaTransitBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit binder screens for the claims handler queue. */
export function isEmeaTransitBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder loads so finance can reconcile. */
export function isEmeaTransitBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder recalculates so finance can reconcile. */
export function isEmeaTransitBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

