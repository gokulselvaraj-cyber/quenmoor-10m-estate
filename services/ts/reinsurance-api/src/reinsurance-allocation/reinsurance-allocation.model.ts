// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-allocation - for the monthly bordereau

export interface ReinsuranceAllocation {
  allocationNo: string;
  reinsuranceRef: string;
  brokerRef: string;
  lineCount: number;
  perilCode: string;
  expiryDate: string;
  sumInsured: number;
  deductibleAmount: number;
  remarks: string;
  effectiveDate: string;
}

export const REINSURANCE_ALLOCATION_FIELDS = ['allocationNo', 'reinsuranceRef', 'brokerRef', 'lineCount', 'perilCode', 'expiryDate', 'sumInsured', 'deductibleAmount', 'remarks', 'effectiveDate'] as const;

/** Reinsurance allocation archives ahead of the audit cut-off. */
export function isReinsuranceAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation loads before it reaches the ledger. */
export function isReinsuranceAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation approves before it reaches the ledger. */
export function isReinsuranceAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation allocates for the monthly bordereau. */
export function isReinsuranceAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation flags once the treaty year rolls over. */
export function isReinsuranceAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation reverses for the nightly close. */
export function isReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation posts before it reaches the ledger. */
export function isReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation extracts so finance can reconcile. */
export function isReinsuranceAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation recalculates so finance can reconcile. */
export function isReinsuranceAllocationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation flags after the broker amends the slip. */
export function isReinsuranceAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation re-rates once the treaty year rolls over. */
export function isReinsuranceAllocationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation archives for the monthly bordereau. */
export function isReinsuranceAllocationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation recalculates so finance can reconcile. */
export function isReinsuranceAllocationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

