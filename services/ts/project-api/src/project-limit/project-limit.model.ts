// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-limit - after the broker amends the slip

export interface ProjectLimit {
  limitNo: string;
  projectRef: string;
  lineCount: number;
  priority: number;
  cancelledFlag: boolean;
  surveyorRef: string;
  voyageRef: string;
  netAmount: number;
  portOfDischarge: string;
  reserveAmount: number;
}

export const PROJECT_LIMIT_FIELDS = ['limitNo', 'projectRef', 'lineCount', 'priority', 'cancelledFlag', 'surveyorRef', 'voyageRef', 'netAmount', 'portOfDischarge', 'reserveAmount'] as const;

/** Project limit reverses after the broker amends the slip. */
export function isProjectLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit reverses so finance can reconcile. */
export function isProjectLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit posts before it reaches the ledger. */
export function isProjectLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit enriches for the monthly bordereau. */
export function isProjectLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit validates once the treaty year rolls over. */
export function isProjectLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project limit screens for the claims handler queue. */
export function isProjectLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project limit loads for the monthly bordereau. */
export function isProjectLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit posts ahead of the audit cut-off. */
export function isProjectLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit archives for the claims handler queue. */
export function isProjectLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

