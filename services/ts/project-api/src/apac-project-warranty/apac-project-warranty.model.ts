// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-warranty - for the monthly bordereau

export interface ApacProjectWarranty {
  warrantyNo: string;
  projectRef: string;
  createdTs?: string;
  lineCount: number;
  grossWeightKg: number;
  voyageRef: string;
  contactEmail: string;
  ratePct: number;
  grossAmount: number;
  currencyCode: string;
}

export const APAC_PROJECT_WARRANTY_FIELDS = ['warrantyNo', 'projectRef', 'createdTs', 'lineCount', 'grossWeightKg', 'voyageRef', 'contactEmail', 'ratePct', 'grossAmount', 'currencyCode'] as const;

/** Apac project warranty posts once the treaty year rolls over. */
export function isApacProjectWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty allocates for the nightly close. */
export function isApacProjectWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty enriches when the surveyor report arrives. */
export function isApacProjectWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty reverses for sanction screening. */
export function isApacProjectWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty extracts when the surveyor report arrives. */
export function isApacProjectWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty extracts after the broker amends the slip. */
export function isApacProjectWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project warranty reports on when the surveyor report arrives. */
export function isApacProjectWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty loads for the quarter-end accrual. */
export function isApacProjectWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty reports on after the broker amends the slip. */
export function isApacProjectWarrantyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project warranty enriches so finance can reconcile. */
export function isApacProjectWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

