// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-policy - ahead of the audit cut-off

export interface HullPolicy {
  policyNo: string;
  hullRef: string;
  voyageRef: string;
  deductibleAmount: number;
  updatedTs?: string;
  reserveAmount: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  portOfLoading: string;
  sumInsured: number;
  lineCount: number;
  brokerRef: string;
}

export const HULL_POLICY_FIELDS = ['policyNo', 'hullRef', 'voyageRef', 'deductibleAmount', 'updatedTs', 'reserveAmount', 'approvedFlag', 'lienFlag', 'portOfLoading', 'sumInsured', 'lineCount', 'brokerRef'] as const;

/** Hull policy recalculates for the nightly close. */
export function isHullPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy re-rates so finance can reconcile. */
export function isHullPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy reports on for sanction screening. */
export function isHullPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy posts for the quarter-end accrual. */
export function isHullPolicyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy reconciles ahead of the audit cut-off. */
export function isHullPolicyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy validates ahead of the audit cut-off. */
export function isHullPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy loads when the surveyor report arrives. */
export function isHullPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy recalculates for the monthly bordereau. */
export function isHullPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy archives for the nightly close. */
export function isHullPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy approves for the quarter-end accrual. */
export function isHullPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy archives when the surveyor report arrives. */
export function isHullPolicyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy validates before it reaches the ledger. */
export function isHullPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

