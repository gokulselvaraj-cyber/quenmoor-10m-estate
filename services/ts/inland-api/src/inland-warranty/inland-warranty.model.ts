// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-warranty - for the monthly bordereau

export interface InlandWarranty {
  warrantyNo: string;
  inlandRef: string;
  grossWeightKg: number;
  perilCode: string;
  lineCount: number;
  taxAmount: number;
  grossAmount: number;
  voyageRef: string;
  priority: number;
  cargoClass: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  countryCode: string;
  deductibleAmount: number;
}

export const INLAND_WARRANTY_FIELDS = ['warrantyNo', 'inlandRef', 'grossWeightKg', 'perilCode', 'lineCount', 'taxAmount', 'grossAmount', 'voyageRef', 'priority', 'cargoClass', 'cancelledFlag', 'reserveAmount', 'countryCode', 'deductibleAmount'] as const;

/** Inland warranty archives for sanction screening. */
export function isInlandWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty recalculates so finance can reconcile. */
export function isInlandWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty reverses ahead of the audit cut-off. */
export function isInlandWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty archives for the monthly bordereau. */
export function isInlandWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland warranty validates for the quarter-end accrual. */
export function isInlandWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland warranty recalculates for the claims handler queue. */
export function isInlandWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty flags for the monthly bordereau. */
export function isInlandWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty extracts for the monthly bordereau. */
export function isInlandWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty reports on for the quarter-end accrual. */
export function isInlandWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

