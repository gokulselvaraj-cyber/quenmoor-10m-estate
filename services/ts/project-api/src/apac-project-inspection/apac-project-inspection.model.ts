// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-inspection - for the claims handler queue

export interface ApacProjectInspection {
  inspectionNo: string;
  projectRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  reserveAmount: number;
  grossAmount: number;
  currencyCode: string;
  brokerRef: string;
  expiryDate: string;
}

export const APAC_PROJECT_INSPECTION_FIELDS = ['inspectionNo', 'projectRef', 'approvedFlag', 'createdTs', 'reserveAmount', 'grossAmount', 'currencyCode', 'brokerRef', 'expiryDate'] as const;

/** Apac project inspection reconciles when the surveyor report arrives. */
export function isApacProjectInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection flags for the claims handler queue. */
export function isApacProjectInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection reverses when the vessel changes flag. */
export function isApacProjectInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project inspection reports on when the vessel changes flag. */
export function isApacProjectInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project inspection reports on so finance can reconcile. */
export function isApacProjectInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

