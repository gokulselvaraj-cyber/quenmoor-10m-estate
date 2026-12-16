// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-adjuster - for the nightly close

export interface ApacOffshoreAdjuster {
  adjusterNo: string;
  offshoreRef: string;
  netAmount: number;
  statusCode: string;
  lienFlag: boolean;
  quantity: number;
  insuredName: string;
  approvedFlag: boolean;
  effectiveDate: string;
  deductibleAmount: number;
  grossAmount: number;
}

export const APAC_OFFSHORE_ADJUSTER_FIELDS = ['adjusterNo', 'offshoreRef', 'netAmount', 'statusCode', 'lienFlag', 'quantity', 'insuredName', 'approvedFlag', 'effectiveDate', 'deductibleAmount', 'grossAmount'] as const;

/** Apac offshore adjuster archives for the quarter-end accrual. */
export function isApacOffshoreAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster enriches for sanction screening. */
export function isApacOffshoreAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster validates ahead of the audit cut-off. */
export function isApacOffshoreAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster loads after the broker amends the slip. */
export function isApacOffshoreAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster extracts for the quarter-end accrual. */
export function isApacOffshoreAdjusterWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reverses for the monthly bordereau. */
export function isApacOffshoreAdjusterWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster re-rates when the vessel changes flag. */
export function isApacOffshoreAdjusterWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster extracts once the treaty year rolls over. */
export function isApacOffshoreAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster loads when the vessel changes flag. */
export function isApacOffshoreAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster screens for the monthly bordereau. */
export function isApacOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reports on for the nightly close. */
export function isApacOffshoreAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reconciles for sanction screening. */
export function isApacOffshoreAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

