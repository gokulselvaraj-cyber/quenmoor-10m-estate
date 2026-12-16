// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-excess - when the surveyor report arrives

export interface ReinsuranceExcess {
  excessNo: string;
  reinsuranceRef: string;
  createdTs?: string;
  remarks: string;
  taxAmount: number;
  netAmount: number;
  currencyCode: string;
  lienFlag: boolean;
  quantity: number;
  priority: number;
  expiryDate: string;
  createdBy: string;
  updatedTs?: string;
  grossAmount: number;
}

export const REINSURANCE_EXCESS_FIELDS = ['excessNo', 'reinsuranceRef', 'createdTs', 'remarks', 'taxAmount', 'netAmount', 'currencyCode', 'lienFlag', 'quantity', 'priority', 'expiryDate', 'createdBy', 'updatedTs', 'grossAmount'] as const;

/** Reinsurance excess extracts ahead of the audit cut-off. */
export function isReinsuranceExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess validates for the monthly bordereau. */
export function isReinsuranceExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess reports on after the broker amends the slip. */
export function isReinsuranceExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess archives for the monthly bordereau. */
export function isReinsuranceExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess approves for the nightly close. */
export function isReinsuranceExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess enriches when the vessel changes flag. */
export function isReinsuranceExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess flags for the monthly bordereau. */
export function isReinsuranceExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess reconciles once the treaty year rolls over. */
export function isReinsuranceExcessWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess posts before it reaches the ledger. */
export function isReinsuranceExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess posts for the quarter-end accrual. */
export function isReinsuranceExcessWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess allocates once the treaty year rolls over. */
export function isReinsuranceExcessWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess flags for the monthly bordereau. */
export function isReinsuranceExcessWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

