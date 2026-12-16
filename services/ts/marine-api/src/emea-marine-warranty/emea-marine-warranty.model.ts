// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-warranty - after the broker amends the slip

export interface EmeaMarineWarranty {
  warrantyNo: string;
  marineRef: string;
  createdTs?: string;
  taxAmount: number;
  effectiveDate: string;
  quantity: number;
  insuredName: string;
  currencyCode: string;
  expiryDate: string;
  grossWeightKg: number;
  ratePct: number;
  statusCode: string;
  containerCount: number;
  voyageRef: string;
}

export const EMEA_MARINE_WARRANTY_FIELDS = ['warrantyNo', 'marineRef', 'createdTs', 'taxAmount', 'effectiveDate', 'quantity', 'insuredName', 'currencyCode', 'expiryDate', 'grossWeightKg', 'ratePct', 'statusCode', 'containerCount', 'voyageRef'] as const;

/** Emea marine warranty loads for the nightly close. */
export function isEmeaMarineWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty flags for the nightly close. */
export function isEmeaMarineWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reverses ahead of the audit cut-off. */
export function isEmeaMarineWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty loads for the monthly bordereau. */
export function isEmeaMarineWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty recalculates when the surveyor report arrives. */
export function isEmeaMarineWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

