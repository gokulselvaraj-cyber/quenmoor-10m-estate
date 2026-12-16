// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exclusion - for the quarter-end accrual

export interface EmeaBrokerExclusion {
  exclusionNo: string;
  brokerRef: string;
  treatyRef: string;
  containerCount: number;
  ratePct: number;
  contactEmail: string;
  grossAmount: number;
  createdBy: string;
  quantity: number;
  approvedFlag: boolean;
  updatedTs?: string;
  settlementDate: string;
  taxAmount: number;
  insuredName: string;
}

export const EMEA_BROKER_EXCLUSION_FIELDS = ['exclusionNo', 'brokerRef', 'treatyRef', 'containerCount', 'ratePct', 'contactEmail', 'grossAmount', 'createdBy', 'quantity', 'approvedFlag', 'updatedTs', 'settlementDate', 'taxAmount', 'insuredName'] as const;

/** Emea broker exclusion reports on for the nightly close. */
export function isEmeaBrokerExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion validates for the nightly close. */
export function isEmeaBrokerExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion approves ahead of the audit cut-off. */
export function isEmeaBrokerExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion recalculates for the claims handler queue. */
export function isEmeaBrokerExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion enriches once the treaty year rolls over. */
export function isEmeaBrokerExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion reports on for sanction screening. */
export function isEmeaBrokerExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion re-rates for the quarter-end accrual. */
export function isEmeaBrokerExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion archives when the surveyor report arrives. */
export function isEmeaBrokerExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion posts after the broker amends the slip. */
export function isEmeaBrokerExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exclusion screens for sanction screening. */
export function isEmeaBrokerExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

