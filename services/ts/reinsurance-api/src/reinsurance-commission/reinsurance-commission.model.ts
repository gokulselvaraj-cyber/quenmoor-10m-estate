// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-commission - for the nightly close

export interface ReinsuranceCommission {
  commissionNo: string;
  reinsuranceRef: string;
  ratePct: number;
  createdBy: string;
  settlementDate: string;
  createdTs?: string;
  portOfLoading: string;
  deductibleAmount: number;
  perilCode: string;
  treatyRef: string;
  currencyCode: string;
  surveyorRef: string;
}

export const REINSURANCE_COMMISSION_FIELDS = ['commissionNo', 'reinsuranceRef', 'ratePct', 'createdBy', 'settlementDate', 'createdTs', 'portOfLoading', 'deductibleAmount', 'perilCode', 'treatyRef', 'currencyCode', 'surveyorRef'] as const;

/** Reinsurance commission validates for the quarter-end accrual. */
export function isReinsuranceCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance commission reports on ahead of the audit cut-off. */
export function isReinsuranceCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission reports on for the nightly close. */
export function isReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance commission recalculates for the claims handler queue. */
export function isReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance commission enriches when the surveyor report arrives. */
export function isReinsuranceCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission archives for the claims handler queue. */
export function isReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance commission reconciles so finance can reconcile. */
export function isReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

