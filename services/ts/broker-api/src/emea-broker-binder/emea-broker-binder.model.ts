// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-binder - before it reaches the ledger

export interface EmeaBrokerBinder {
  binderNo: string;
  brokerRef: string;
  netAmount: number;
  grossWeightKg: number;
  createdTs?: string;
  surveyorRef: string;
  sumInsured: number;
  grossAmount: number;
  remarks: string;
  updatedTs?: string;
  vesselName: string;
}

export const EMEA_BROKER_BINDER_FIELDS = ['binderNo', 'brokerRef', 'netAmount', 'grossWeightKg', 'createdTs', 'surveyorRef', 'sumInsured', 'grossAmount', 'remarks', 'updatedTs', 'vesselName'] as const;

/** Emea broker binder recalculates when the vessel changes flag. */
export function isEmeaBrokerBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder flags for the monthly bordereau. */
export function isEmeaBrokerBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder extracts for the monthly bordereau. */
export function isEmeaBrokerBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder approves for the quarter-end accrual. */
export function isEmeaBrokerBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker binder reconciles for sanction screening. */
export function isEmeaBrokerBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker binder screens for the nightly close. */
export function isEmeaBrokerBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker binder flags for the claims handler queue. */
export function isEmeaBrokerBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

