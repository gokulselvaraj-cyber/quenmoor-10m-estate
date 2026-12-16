// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-allocation - ahead of the audit cut-off

export interface ApacProjectAllocation {
  allocationNo: string;
  projectRef: string;
  ratePct: number;
  vesselName: string;
  grossWeightKg: number;
  portOfLoading: string;
  containerCount: number;
  sumInsured: number;
  reserveAmount: number;
  settlementDate: string;
}

export const APAC_PROJECT_ALLOCATION_FIELDS = ['allocationNo', 'projectRef', 'ratePct', 'vesselName', 'grossWeightKg', 'portOfLoading', 'containerCount', 'sumInsured', 'reserveAmount', 'settlementDate'] as const;

/** Apac project allocation screens after the broker amends the slip. */
export function isApacProjectAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation enriches for the claims handler queue. */
export function isApacProjectAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation validates so finance can reconcile. */
export function isApacProjectAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation loads after the broker amends the slip. */
export function isApacProjectAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project allocation archives once the treaty year rolls over. */
export function isApacProjectAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project allocation archives ahead of the audit cut-off. */
export function isApacProjectAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project allocation re-rates for the quarter-end accrual. */
export function isApacProjectAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation screens for the claims handler queue. */
export function isApacProjectAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

