// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-policy - for the quarter-end accrual

export interface OffshorePolicy {
  policyNo: string;
  offshoreRef: string;
  remarks: string;
  surveyorRef: string;
  containerCount: number;
  perilCode: string;
  approvedFlag: boolean;
  lineCount: number;
  statusCode: string;
}

export const OFFSHORE_POLICY_FIELDS = ['policyNo', 'offshoreRef', 'remarks', 'surveyorRef', 'containerCount', 'perilCode', 'approvedFlag', 'lineCount', 'statusCode'] as const;

/** Offshore policy reverses when the surveyor report arrives. */
export function isOffshorePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy reconciles for sanction screening. */
export function isOffshorePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy re-rates before it reaches the ledger. */
export function isOffshorePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy loads for the quarter-end accrual. */
export function isOffshorePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy approves when the vessel changes flag. */
export function isOffshorePolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy validates for the monthly bordereau. */
export function isOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy enriches so finance can reconcile. */
export function isOffshorePolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy recalculates for the monthly bordereau. */
export function isOffshorePolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy extracts before it reaches the ledger. */
export function isOffshorePolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy recalculates before it reaches the ledger. */
export function isOffshorePolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

