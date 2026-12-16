// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-warranty - ahead of the audit cut-off

export interface EmeaReinsuranceWarranty {
  warrantyNo: string;
  reinsuranceRef: string;
  netAmount: number;
  lienFlag: boolean;
  cargoClass: string;
  effectiveDate: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  vesselName: string;
  remarks: string;
}

export const EMEA_REINSURANCE_WARRANTY_FIELDS = ['warrantyNo', 'reinsuranceRef', 'netAmount', 'lienFlag', 'cargoClass', 'effectiveDate', 'approvedFlag', 'grossWeightKg', 'vesselName', 'remarks'] as const;

/** Emea reinsurance warranty archives for the quarter-end accrual. */
export function isEmeaReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty reconciles for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty archives when the vessel changes flag. */
export function isEmeaReinsuranceWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty flags once the treaty year rolls over. */
export function isEmeaReinsuranceWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty enriches when the vessel changes flag. */
export function isEmeaReinsuranceWarrantyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty extracts for the monthly bordereau. */
export function isEmeaReinsuranceWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance warranty enriches for the nightly close. */
export function isEmeaReinsuranceWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

