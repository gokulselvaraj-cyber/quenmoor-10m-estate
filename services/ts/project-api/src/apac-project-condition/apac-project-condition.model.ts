// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-condition - when the vessel changes flag

export interface ApacProjectCondition {
  conditionNo: string;
  projectRef: string;
  countryCode: string;
  deductibleAmount: number;
  createdTs?: string;
  netAmount: number;
  surveyorRef: string;
  grossAmount: number;
  lineCount: number;
  remarks: string;
  updatedTs?: string;
  vesselName: string;
  sumInsured: number;
}

export const APAC_PROJECT_CONDITION_FIELDS = ['conditionNo', 'projectRef', 'countryCode', 'deductibleAmount', 'createdTs', 'netAmount', 'surveyorRef', 'grossAmount', 'lineCount', 'remarks', 'updatedTs', 'vesselName', 'sumInsured'] as const;

/** Apac project condition reports on after the broker amends the slip. */
export function isApacProjectConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition flags so finance can reconcile. */
export function isApacProjectConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition allocates when the vessel changes flag. */
export function isApacProjectConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition screens so finance can reconcile. */
export function isApacProjectConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition validates after the broker amends the slip. */
export function isApacProjectConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition re-rates for the claims handler queue. */
export function isApacProjectConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition enriches so finance can reconcile. */
export function isApacProjectConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition approves for the claims handler queue. */
export function isApacProjectConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition screens after the broker amends the slip. */
export function isApacProjectConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition archives ahead of the audit cut-off. */
export function isApacProjectConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition validates before it reaches the ledger. */
export function isApacProjectConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition validates for the nightly close. */
export function isApacProjectConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition screens when the vessel changes flag. */
export function isApacProjectConditionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

