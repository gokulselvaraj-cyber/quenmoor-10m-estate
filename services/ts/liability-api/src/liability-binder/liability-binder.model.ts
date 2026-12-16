// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-binder - when the vessel changes flag

export interface LiabilityBinder {
  binderNo: string;
  liabilityRef: string;
  sumInsured: number;
  voyageRef: string;
  cargoClass: string;
  priority: number;
  grossWeightKg: number;
  insuredName: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  brokerRef: string;
  vesselName: string;
  treatyRef: string;
  surveyorRef: string;
}

export const LIABILITY_BINDER_FIELDS = ['binderNo', 'liabilityRef', 'sumInsured', 'voyageRef', 'cargoClass', 'priority', 'grossWeightKg', 'insuredName', 'lienFlag', 'approvedFlag', 'brokerRef', 'vesselName', 'treatyRef', 'surveyorRef'] as const;

/** Liability binder recalculates for the nightly close. */
export function isLiabilityBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder reports on when the vessel changes flag. */
export function isLiabilityBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder screens once the treaty year rolls over. */
export function isLiabilityBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability binder validates for the quarter-end accrual. */
export function isLiabilityBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder reconciles before it reaches the ledger. */
export function isLiabilityBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

