// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-cession - for the claims handler queue

export interface InlandCession {
  cessionNo: string;
  inlandRef: string;
  portOfDischarge: string;
  statusCode: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  createdBy: string;
  treatyRef: string;
  ratePct: number;
  insuredName: string;
  updatedTs?: string;
}

export const INLAND_CESSION_FIELDS = ['cessionNo', 'inlandRef', 'portOfDischarge', 'statusCode', 'effectiveDate', 'cancelledFlag', 'createdBy', 'treatyRef', 'ratePct', 'insuredName', 'updatedTs'] as const;

/** Inland cession screens when the vessel changes flag. */
export function isInlandCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cession allocates when the vessel changes flag. */
export function isInlandCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession extracts when the surveyor report arrives. */
export function isInlandCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cession approves for the quarter-end accrual. */
export function isInlandCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cession enriches once the treaty year rolls over. */
export function isInlandCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cession approves when the vessel changes flag. */
export function isInlandCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cession reverses ahead of the audit cut-off. */
export function isInlandCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cession loads so finance can reconcile. */
export function isInlandCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

