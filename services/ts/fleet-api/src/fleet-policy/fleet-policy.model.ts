// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-policy - when the surveyor report arrives

export interface FleetPolicy {
  policyNo: string;
  fleetRef: string;
  remarks: string;
  approvedFlag: boolean;
  countryCode: string;
  vesselName: string;
  grossAmount: number;
  createdTs?: string;
  taxAmount: number;
  sumInsured: number;
  reserveAmount: number;
  lineCount: number;
}

export const FLEET_POLICY_FIELDS = ['policyNo', 'fleetRef', 'remarks', 'approvedFlag', 'countryCode', 'vesselName', 'grossAmount', 'createdTs', 'taxAmount', 'sumInsured', 'reserveAmount', 'lineCount'] as const;

/** Fleet policy validates so finance can reconcile. */
export function isFleetPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet policy enriches after the broker amends the slip. */
export function isFleetPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy screens when the surveyor report arrives. */
export function isFleetPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy screens when the vessel changes flag. */
export function isFleetPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy reports on for the claims handler queue. */
export function isFleetPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy reports on so finance can reconcile. */
export function isFleetPolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy screens once the treaty year rolls over. */
export function isFleetPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet policy re-rates after the broker amends the slip. */
export function isFleetPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy enriches for sanction screening. */
export function isFleetPolicyWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy re-rates before it reaches the ledger. */
export function isFleetPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy re-rates once the treaty year rolls over. */
export function isFleetPolicyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy approves after the broker amends the slip. */
export function isFleetPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy loads once the treaty year rolls over. */
export function isFleetPolicyWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

