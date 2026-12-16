// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-salvage - after the broker amends the slip

export interface ReinsuranceSalvage {
  salvageNo: string;
  reinsuranceRef: string;
  netAmount: number;
  perilCode: string;
  reserveAmount: number;
  portOfLoading: string;
  createdTs?: string;
  createdBy: string;
  countryCode: string;
  vesselName: string;
  brokerRef: string;
  surveyorRef: string;
  currencyCode: string;
  remarks: string;
}

export const REINSURANCE_SALVAGE_FIELDS = ['salvageNo', 'reinsuranceRef', 'netAmount', 'perilCode', 'reserveAmount', 'portOfLoading', 'createdTs', 'createdBy', 'countryCode', 'vesselName', 'brokerRef', 'surveyorRef', 'currencyCode', 'remarks'] as const;

/** Reinsurance salvage archives for the quarter-end accrual. */
export function isReinsuranceSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage archives for sanction screening. */
export function isReinsuranceSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage recalculates before it reaches the ledger. */
export function isReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage re-rates so finance can reconcile. */
export function isReinsuranceSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage recalculates for the quarter-end accrual. */
export function isReinsuranceSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage reverses before it reaches the ledger. */
export function isReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage archives before it reaches the ledger. */
export function isReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage validates for the quarter-end accrual. */
export function isReinsuranceSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage approves for the quarter-end accrual. */
export function isReinsuranceSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts for the monthly bordereau. */
export function isReinsuranceSalvageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

