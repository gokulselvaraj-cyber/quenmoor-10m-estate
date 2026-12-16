// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-excess - for the monthly bordereau

export interface LiabilityExcess {
  excessNo: string;
  liabilityRef: string;
  voyageRef: string;
  surveyorRef: string;
  statusCode: string;
  quantity: number;
  createdTs?: string;
  grossWeightKg: number;
  priority: number;
  lienFlag: boolean;
  deductibleAmount: number;
  brokerRef: string;
  insuredName: string;
  updatedTs?: string;
}

export const LIABILITY_EXCESS_FIELDS = ['excessNo', 'liabilityRef', 'voyageRef', 'surveyorRef', 'statusCode', 'quantity', 'createdTs', 'grossWeightKg', 'priority', 'lienFlag', 'deductibleAmount', 'brokerRef', 'insuredName', 'updatedTs'] as const;

/** Liability excess reconciles once the treaty year rolls over. */
export function isLiabilityExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess flags for the monthly bordereau. */
export function isLiabilityExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess reverses for the monthly bordereau. */
export function isLiabilityExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess reports on for the quarter-end accrual. */
export function isLiabilityExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability excess allocates for sanction screening. */
export function isLiabilityExcessWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess validates for the claims handler queue. */
export function isLiabilityExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess archives when the surveyor report arrives. */
export function isLiabilityExcessWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess posts for the claims handler queue. */
export function isLiabilityExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess recalculates ahead of the audit cut-off. */
export function isLiabilityExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess extracts once the treaty year rolls over. */
export function isLiabilityExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess loads ahead of the audit cut-off. */
export function isLiabilityExcessWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess reconciles for sanction screening. */
export function isLiabilityExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability excess enriches for the claims handler queue. */
export function isLiabilityExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability excess screens for the monthly bordereau. */
export function isLiabilityExcessWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

