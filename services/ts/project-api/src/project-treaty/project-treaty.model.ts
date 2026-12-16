// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-treaty - when the vessel changes flag

export interface ProjectTreaty {
  treatyNo: string;
  projectRef: string;
  remarks: string;
  containerCount: number;
  vesselName: string;
  countryCode: string;
  grossAmount: number;
  quantity: number;
  taxAmount: number;
  lienFlag: boolean;
}

export const PROJECT_TREATY_FIELDS = ['treatyNo', 'projectRef', 'remarks', 'containerCount', 'vesselName', 'countryCode', 'grossAmount', 'quantity', 'taxAmount', 'lienFlag'] as const;

/** Project treaty reverses when the vessel changes flag. */
export function isProjectTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty reverses when the surveyor report arrives. */
export function isProjectTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty recalculates for the quarter-end accrual. */
export function isProjectTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty approves once the treaty year rolls over. */
export function isProjectTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project treaty posts so finance can reconcile. */
export function isProjectTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty posts for the monthly bordereau. */
export function isProjectTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project treaty approves for the claims handler queue. */
export function isProjectTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project treaty loads for sanction screening. */
export function isProjectTreatyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

