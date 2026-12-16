// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-condition - once the treaty year rolls over

export interface ApacReinsuranceCondition {
  conditionNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  approvedFlag: boolean;
  containerCount: number;
  insuredName: string;
  updatedTs?: string;
  remarks: string;
  deductibleAmount: number;
  effectiveDate: string;
  portOfDischarge: string;
  expiryDate: string;
}

export const APAC_REINSURANCE_CONDITION_FIELDS = ['conditionNo', 'reinsuranceRef', 'settlementDate', 'approvedFlag', 'containerCount', 'insuredName', 'updatedTs', 'remarks', 'deductibleAmount', 'effectiveDate', 'portOfDischarge', 'expiryDate'] as const;

/** Apac reinsurance condition enriches for sanction screening. */
export function isApacReinsuranceConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition extracts for the claims handler queue. */
export function isApacReinsuranceConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition archives for the nightly close. */
export function isApacReinsuranceConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition recalculates before it reaches the ledger. */
export function isApacReinsuranceConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reconciles for the claims handler queue. */
export function isApacReinsuranceConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition screens once the treaty year rolls over. */
export function isApacReinsuranceConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reverses for the nightly close. */
export function isApacReinsuranceConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition loads for the quarter-end accrual. */
export function isApacReinsuranceConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition validates once the treaty year rolls over. */
export function isApacReinsuranceConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reports on before it reaches the ledger. */
export function isApacReinsuranceConditionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition enriches when the surveyor report arrives. */
export function isApacReinsuranceConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

