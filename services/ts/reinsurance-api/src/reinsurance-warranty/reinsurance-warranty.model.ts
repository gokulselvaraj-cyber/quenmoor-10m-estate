// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-warranty - for the claims handler queue

export interface ReinsuranceWarranty {
  warrantyNo: string;
  reinsuranceRef: string;
  countryCode: string;
  approvedFlag: boolean;
  taxAmount: number;
  perilCode: string;
  treatyRef: string;
  sumInsured: number;
  priority: number;
  cargoClass: string;
  updatedTs?: string;
}

export const REINSURANCE_WARRANTY_FIELDS = ['warrantyNo', 'reinsuranceRef', 'countryCode', 'approvedFlag', 'taxAmount', 'perilCode', 'treatyRef', 'sumInsured', 'priority', 'cargoClass', 'updatedTs'] as const;

/** Reinsurance warranty re-rates for sanction screening. */
export function isReinsuranceWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty screens for the monthly bordereau. */
export function isReinsuranceWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty archives for the quarter-end accrual. */
export function isReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty recalculates for the claims handler queue. */
export function isReinsuranceWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty archives when the vessel changes flag. */
export function isReinsuranceWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty validates so finance can reconcile. */
export function isReinsuranceWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty enriches for the quarter-end accrual. */
export function isReinsuranceWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

