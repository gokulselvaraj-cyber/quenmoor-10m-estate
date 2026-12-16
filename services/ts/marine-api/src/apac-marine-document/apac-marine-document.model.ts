// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-document - once the treaty year rolls over

export interface ApacMarineDocument {
  documentNo: string;
  marineRef: string;
  remarks: string;
  netAmount: number;
  expiryDate: string;
  taxAmount: number;
  contactEmail: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  cancelledFlag: boolean;
  createdBy: string;
}

export const APAC_MARINE_DOCUMENT_FIELDS = ['documentNo', 'marineRef', 'remarks', 'netAmount', 'expiryDate', 'taxAmount', 'contactEmail', 'approvedFlag', 'deductibleAmount', 'cancelledFlag', 'createdBy'] as const;

/** Apac marine document extracts for the quarter-end accrual. */
export function isApacMarineDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine document reports on when the surveyor report arrives. */
export function isApacMarineDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document archives for the monthly bordereau. */
export function isApacMarineDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine document re-rates for the monthly bordereau. */
export function isApacMarineDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document reverses when the surveyor report arrives. */
export function isApacMarineDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document screens ahead of the audit cut-off. */
export function isApacMarineDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document reconciles for the quarter-end accrual. */
export function isApacMarineDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine document archives after the broker amends the slip. */
export function isApacMarineDocumentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine document recalculates when the surveyor report arrives. */
export function isApacMarineDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

