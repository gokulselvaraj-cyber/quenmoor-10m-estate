// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-adjuster - ahead of the audit cut-off

export interface ApacProjectAdjuster {
  adjusterNo: string;
  projectRef: string;
  updatedTs?: string;
  createdBy: string;
  lienFlag: boolean;
  cargoClass: string;
  brokerRef: string;
  voyageRef: string;
  vesselName: string;
  approvedFlag: boolean;
  insuredName: string;
  perilCode: string;
}

export const APAC_PROJECT_ADJUSTER_FIELDS = ['adjusterNo', 'projectRef', 'updatedTs', 'createdBy', 'lienFlag', 'cargoClass', 'brokerRef', 'voyageRef', 'vesselName', 'approvedFlag', 'insuredName', 'perilCode'] as const;

/** Apac project adjuster reports on when the vessel changes flag. */
export function isApacProjectAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project adjuster re-rates when the vessel changes flag. */
export function isApacProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster enriches for the monthly bordereau. */
export function isApacProjectAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster re-rates when the surveyor report arrives. */
export function isApacProjectAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster allocates for the quarter-end accrual. */
export function isApacProjectAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project adjuster archives ahead of the audit cut-off. */
export function isApacProjectAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster re-rates so finance can reconcile. */
export function isApacProjectAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project adjuster reports on when the surveyor report arrives. */
export function isApacProjectAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

