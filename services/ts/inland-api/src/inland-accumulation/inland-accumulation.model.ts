// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-accumulation - when the surveyor report arrives

export interface InlandAccumulation {
  accumulationNo: string;
  inlandRef: string;
  voyageRef: string;
  grossAmount: number;
  expiryDate: string;
  lineCount: number;
  approvedFlag: boolean;
  surveyorRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  netAmount: number;
  vesselName: string;
  cargoClass: string;
  portOfLoading: string;
}

export const INLAND_ACCUMULATION_FIELDS = ['accumulationNo', 'inlandRef', 'voyageRef', 'grossAmount', 'expiryDate', 'lineCount', 'approvedFlag', 'surveyorRef', 'grossWeightKg', 'lienFlag', 'netAmount', 'vesselName', 'cargoClass', 'portOfLoading'] as const;

/** Inland accumulation reconciles for the quarter-end accrual. */
export function isInlandAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation approves so finance can reconcile. */
export function isInlandAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation validates for the monthly bordereau. */
export function isInlandAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation screens once the treaty year rolls over. */
export function isInlandAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation screens so finance can reconcile. */
export function isInlandAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation flags for the monthly bordereau. */
export function isInlandAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation recalculates before it reaches the ledger. */
export function isInlandAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation approves for the monthly bordereau. */
export function isInlandAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation screens so finance can reconcile. */
export function isInlandAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation posts for the quarter-end accrual. */
export function isInlandAccumulationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation reverses before it reaches the ledger. */
export function isInlandAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

