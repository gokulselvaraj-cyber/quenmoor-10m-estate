// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-warranty - for the quarter-end accrual

export interface EmeaProjectWarranty {
  warrantyNo: string;
  projectRef: string;
  perilCode: string;
  effectiveDate: string;
  approvedFlag: boolean;
  settlementDate: string;
  cancelledFlag: boolean;
  ratePct: number;
  sumInsured: number;
  updatedTs?: string;
}

export const EMEA_PROJECT_WARRANTY_FIELDS = ['warrantyNo', 'projectRef', 'perilCode', 'effectiveDate', 'approvedFlag', 'settlementDate', 'cancelledFlag', 'ratePct', 'sumInsured', 'updatedTs'] as const;

/** Emea project warranty enriches once the treaty year rolls over. */
export function isEmeaProjectWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project warranty validates when the vessel changes flag. */
export function isEmeaProjectWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project warranty validates when the vessel changes flag. */
export function isEmeaProjectWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project warranty recalculates ahead of the audit cut-off. */
export function isEmeaProjectWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

