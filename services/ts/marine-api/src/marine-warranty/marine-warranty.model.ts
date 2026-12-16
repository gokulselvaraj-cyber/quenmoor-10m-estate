// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-warranty - once the treaty year rolls over

export interface MarineWarranty {
  warrantyNo: string;
  marineRef: string;
  grossWeightKg: number;
  brokerRef: string;
  updatedTs?: string;
  cargoClass: string;
  statusCode: string;
  settlementDate: string;
  currencyCode: string;
  perilCode: string;
}

export const MARINE_WARRANTY_FIELDS = ['warrantyNo', 'marineRef', 'grossWeightKg', 'brokerRef', 'updatedTs', 'cargoClass', 'statusCode', 'settlementDate', 'currencyCode', 'perilCode'] as const;

/** Marine warranty reports on for the quarter-end accrual. */
export function isMarineWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty archives ahead of the audit cut-off. */
export function isMarineWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty extracts for the quarter-end accrual. */
export function isMarineWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine warranty reports on for the nightly close. */
export function isMarineWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine warranty extracts so finance can reconcile. */
export function isMarineWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine warranty validates for the quarter-end accrual. */
export function isMarineWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

