// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cession - for sanction screening

export interface EmeaInlandCession {
  cessionNo: string;
  inlandRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  createdBy: string;
  remarks: string;
  taxAmount: number;
  perilCode: string;
  cancelledFlag: boolean;
  voyageRef: string;
  cargoClass: string;
  expiryDate: string;
  grossAmount: number;
  insuredName: string;
}

export const EMEA_INLAND_CESSION_FIELDS = ['cessionNo', 'inlandRef', 'deductibleAmount', 'grossWeightKg', 'createdBy', 'remarks', 'taxAmount', 'perilCode', 'cancelledFlag', 'voyageRef', 'cargoClass', 'expiryDate', 'grossAmount', 'insuredName'] as const;

/** Emea inland cession archives for the quarter-end accrual. */
export function isEmeaInlandCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession screens for the claims handler queue. */
export function isEmeaInlandCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession recalculates for the nightly close. */
export function isEmeaInlandCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession archives for the quarter-end accrual. */
export function isEmeaInlandCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession recalculates when the vessel changes flag. */
export function isEmeaInlandCessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession allocates when the vessel changes flag. */
export function isEmeaInlandCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession validates for the quarter-end accrual. */
export function isEmeaInlandCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession recalculates after the broker amends the slip. */
export function isEmeaInlandCessionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession validates ahead of the audit cut-off. */
export function isEmeaInlandCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession screens for the quarter-end accrual. */
export function isEmeaInlandCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession posts once the treaty year rolls over. */
export function isEmeaInlandCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession extracts ahead of the audit cut-off. */
export function isEmeaInlandCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession reconciles for the nightly close. */
export function isEmeaInlandCessionWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession recalculates for the quarter-end accrual. */
export function isEmeaInlandCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

