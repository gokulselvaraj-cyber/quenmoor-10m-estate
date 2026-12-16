// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-warranty - ahead of the audit cut-off

export interface EmeaInlandWarranty {
  warrantyNo: string;
  inlandRef: string;
  reserveAmount: number;
  sumInsured: number;
  vesselName: string;
  taxAmount: number;
  currencyCode: string;
  statusCode: string;
  netAmount: number;
  settlementDate: string;
  containerCount: number;
  grossWeightKg: number;
  voyageRef: string;
  priority: number;
}

export const EMEA_INLAND_WARRANTY_FIELDS = ['warrantyNo', 'inlandRef', 'reserveAmount', 'sumInsured', 'vesselName', 'taxAmount', 'currencyCode', 'statusCode', 'netAmount', 'settlementDate', 'containerCount', 'grossWeightKg', 'voyageRef', 'priority'] as const;

/** Emea inland warranty re-rates for the claims handler queue. */
export function isEmeaInlandWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty validates for sanction screening. */
export function isEmeaInlandWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty recalculates after the broker amends the slip. */
export function isEmeaInlandWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts for sanction screening. */
export function isEmeaInlandWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty enriches for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts so finance can reconcile. */
export function isEmeaInlandWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty archives for sanction screening. */
export function isEmeaInlandWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts for the nightly close. */
export function isEmeaInlandWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty loads for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty recalculates for the nightly close. */
export function isEmeaInlandWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reports on after the broker amends the slip. */
export function isEmeaInlandWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty screens for the claims handler queue. */
export function isEmeaInlandWarrantyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reports on for the nightly close. */
export function isEmeaInlandWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

