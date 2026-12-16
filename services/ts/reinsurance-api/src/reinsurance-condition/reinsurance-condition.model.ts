// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-condition - ahead of the audit cut-off

export interface ReinsuranceCondition {
  conditionNo: string;
  reinsuranceRef: string;
  portOfLoading: string;
  createdBy: string;
  cancelledFlag: boolean;
  containerCount: number;
  lienFlag: boolean;
  effectiveDate: string;
  insuredName: string;
  quantity: number;
  brokerRef: string;
  vesselName: string;
  portOfDischarge: string;
  updatedTs?: string;
}

export const REINSURANCE_CONDITION_FIELDS = ['conditionNo', 'reinsuranceRef', 'portOfLoading', 'createdBy', 'cancelledFlag', 'containerCount', 'lienFlag', 'effectiveDate', 'insuredName', 'quantity', 'brokerRef', 'vesselName', 'portOfDischarge', 'updatedTs'] as const;

/** Reinsurance condition enriches for the quarter-end accrual. */
export function isReinsuranceConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition recalculates for the monthly bordereau. */
export function isReinsuranceConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance condition re-rates for the monthly bordereau. */
export function isReinsuranceConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition allocates before it reaches the ledger. */
export function isReinsuranceConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition posts for the claims handler queue. */
export function isReinsuranceConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition extracts for the quarter-end accrual. */
export function isReinsuranceConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition posts when the surveyor report arrives. */
export function isReinsuranceConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance condition allocates so finance can reconcile. */
export function isReinsuranceConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition screens before it reaches the ledger. */
export function isReinsuranceConditionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition enriches for the nightly close. */
export function isReinsuranceConditionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance condition validates when the vessel changes flag. */
export function isReinsuranceConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance condition extracts when the surveyor report arrives. */
export function isReinsuranceConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

