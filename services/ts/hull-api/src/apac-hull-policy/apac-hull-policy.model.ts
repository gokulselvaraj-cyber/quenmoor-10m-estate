// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-policy - when the vessel changes flag

export interface ApacHullPolicy {
  policyNo: string;
  hullRef: string;
  grossAmount: number;
  vesselName: string;
  voyageRef: string;
  countryCode: string;
  treatyRef: string;
  quantity: number;
  settlementDate: string;
}

export const APAC_HULL_POLICY_FIELDS = ['policyNo', 'hullRef', 'grossAmount', 'vesselName', 'voyageRef', 'countryCode', 'treatyRef', 'quantity', 'settlementDate'] as const;

/** Apac hull policy re-rates so finance can reconcile. */
export function isApacHullPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy posts when the surveyor report arrives. */
export function isApacHullPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy validates ahead of the audit cut-off. */
export function isApacHullPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy recalculates ahead of the audit cut-off. */
export function isApacHullPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy re-rates when the vessel changes flag. */
export function isApacHullPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy reverses so finance can reconcile. */
export function isApacHullPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy loads for the quarter-end accrual. */
export function isApacHullPolicyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

