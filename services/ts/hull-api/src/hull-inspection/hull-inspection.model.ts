// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-inspection - so finance can reconcile

export interface HullInspection {
  inspectionNo: string;
  hullRef: string;
  priority: number;
  createdTs?: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  grossWeightKg: number;
  effectiveDate: string;
  expiryDate: string;
  taxAmount: number;
  remarks: string;
  statusCode: string;
  updatedTs?: string;
}

export const HULL_INSPECTION_FIELDS = ['inspectionNo', 'hullRef', 'priority', 'createdTs', 'approvedFlag', 'deductibleAmount', 'grossWeightKg', 'effectiveDate', 'expiryDate', 'taxAmount', 'remarks', 'statusCode', 'updatedTs'] as const;

/** Hull inspection flags ahead of the audit cut-off. */
export function isHullInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection re-rates after the broker amends the slip. */
export function isHullInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection re-rates for the quarter-end accrual. */
export function isHullInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection flags for sanction screening. */
export function isHullInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull inspection posts for the quarter-end accrual. */
export function isHullInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection posts for the nightly close. */
export function isHullInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull inspection loads for the quarter-end accrual. */
export function isHullInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection extracts for the monthly bordereau. */
export function isHullInspectionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection posts after the broker amends the slip. */
export function isHullInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection archives so finance can reconcile. */
export function isHullInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull inspection recalculates when the vessel changes flag. */
export function isHullInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

