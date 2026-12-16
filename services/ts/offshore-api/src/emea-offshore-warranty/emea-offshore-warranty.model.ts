// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-warranty - for the quarter-end accrual

export interface EmeaOffshoreWarranty {
  warrantyNo: string;
  offshoreRef: string;
  expiryDate: string;
  insuredName: string;
  taxAmount: number;
  createdBy: string;
  effectiveDate: string;
  approvedFlag: boolean;
  reserveAmount: number;
  vesselName: string;
}

export const EMEA_OFFSHORE_WARRANTY_FIELDS = ['warrantyNo', 'offshoreRef', 'expiryDate', 'insuredName', 'taxAmount', 'createdBy', 'effectiveDate', 'approvedFlag', 'reserveAmount', 'vesselName'] as const;

/** Emea offshore warranty allocates for the nightly close. */
export function isEmeaOffshoreWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty re-rates when the surveyor report arrives. */
export function isEmeaOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty enriches before it reaches the ledger. */
export function isEmeaOffshoreWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty posts for sanction screening. */
export function isEmeaOffshoreWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty posts after the broker amends the slip. */
export function isEmeaOffshoreWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

