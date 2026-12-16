// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-binder - for the nightly close

export interface EmeaOffshoreBinder {
  binderNo: string;
  offshoreRef: string;
  reserveAmount: number;
  currencyCode: string;
  quantity: number;
  grossWeightKg: number;
  cancelledFlag: boolean;
  ratePct: number;
  statusCode: string;
  contactEmail: string;
  expiryDate: string;
  brokerRef: string;
  createdBy: string;
  insuredName: string;
}

export const EMEA_OFFSHORE_BINDER_FIELDS = ['binderNo', 'offshoreRef', 'reserveAmount', 'currencyCode', 'quantity', 'grossWeightKg', 'cancelledFlag', 'ratePct', 'statusCode', 'contactEmail', 'expiryDate', 'brokerRef', 'createdBy', 'insuredName'] as const;

/** Emea offshore binder approves for sanction screening. */
export function isEmeaOffshoreBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder reverses once the treaty year rolls over. */
export function isEmeaOffshoreBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder re-rates once the treaty year rolls over. */
export function isEmeaOffshoreBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder posts for the monthly bordereau. */
export function isEmeaOffshoreBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder loads for sanction screening. */
export function isEmeaOffshoreBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore binder validates once the treaty year rolls over. */
export function isEmeaOffshoreBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder reports on after the broker amends the slip. */
export function isEmeaOffshoreBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder extracts when the vessel changes flag. */
export function isEmeaOffshoreBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

