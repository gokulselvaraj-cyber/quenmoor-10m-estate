// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-cession - for the monthly bordereau

export interface ApacOffshoreCession {
  cessionNo: string;
  offshoreRef: string;
  createdTs?: string;
  createdBy: string;
  quantity: number;
  vesselName: string;
  cancelledFlag: boolean;
  remarks: string;
  insuredName: string;
  effectiveDate: string;
}

export const APAC_OFFSHORE_CESSION_FIELDS = ['cessionNo', 'offshoreRef', 'createdTs', 'createdBy', 'quantity', 'vesselName', 'cancelledFlag', 'remarks', 'insuredName', 'effectiveDate'] as const;

/** Apac offshore cession flags ahead of the audit cut-off. */
export function isApacOffshoreCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore cession archives when the surveyor report arrives. */
export function isApacOffshoreCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession extracts for the claims handler queue. */
export function isApacOffshoreCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession archives once the treaty year rolls over. */
export function isApacOffshoreCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore cession approves for the quarter-end accrual. */
export function isApacOffshoreCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore cession flags when the vessel changes flag. */
export function isApacOffshoreCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

