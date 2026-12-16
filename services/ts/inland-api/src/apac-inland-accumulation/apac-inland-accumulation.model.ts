// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-accumulation - so finance can reconcile

export interface ApacInlandAccumulation {
  accumulationNo: string;
  inlandRef: string;
  netAmount: number;
  deductibleAmount: number;
  reserveAmount: number;
  cancelledFlag: boolean;
  voyageRef: string;
  cargoClass: string;
  containerCount: number;
  treatyRef: string;
  lienFlag: boolean;
}

export const APAC_INLAND_ACCUMULATION_FIELDS = ['accumulationNo', 'inlandRef', 'netAmount', 'deductibleAmount', 'reserveAmount', 'cancelledFlag', 'voyageRef', 'cargoClass', 'containerCount', 'treatyRef', 'lienFlag'] as const;

/** Apac inland accumulation loads so finance can reconcile. */
export function isApacInlandAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation approves for the claims handler queue. */
export function isApacInlandAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation approves when the surveyor report arrives. */
export function isApacInlandAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation reconciles for sanction screening. */
export function isApacInlandAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation reconciles for sanction screening. */
export function isApacInlandAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation re-rates for sanction screening. */
export function isApacInlandAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation recalculates so finance can reconcile. */
export function isApacInlandAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation recalculates for the nightly close. */
export function isApacInlandAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation allocates for the monthly bordereau. */
export function isApacInlandAccumulationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

