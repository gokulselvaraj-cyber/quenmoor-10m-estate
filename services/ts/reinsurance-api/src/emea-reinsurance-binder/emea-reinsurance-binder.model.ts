// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-binder - when the vessel changes flag

export interface EmeaReinsuranceBinder {
  binderNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  brokerRef: string;
  quantity: number;
  cargoClass: string;
  perilCode: string;
  approvedFlag: boolean;
  ratePct: number;
  voyageRef: string;
  netAmount: number;
  priority: number;
}

export const EMEA_REINSURANCE_BINDER_FIELDS = ['binderNo', 'reinsuranceRef', 'grossWeightKg', 'surveyorRef', 'brokerRef', 'quantity', 'cargoClass', 'perilCode', 'approvedFlag', 'ratePct', 'voyageRef', 'netAmount', 'priority'] as const;

/** Emea reinsurance binder enriches after the broker amends the slip. */
export function isEmeaReinsuranceBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder enriches when the surveyor report arrives. */
export function isEmeaReinsuranceBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder posts for the monthly bordereau. */
export function isEmeaReinsuranceBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder posts for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

