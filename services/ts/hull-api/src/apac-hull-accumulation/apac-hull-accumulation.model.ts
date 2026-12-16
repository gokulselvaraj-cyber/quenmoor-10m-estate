// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-accumulation - after the broker amends the slip

export interface ApacHullAccumulation {
  accumulationNo: string;
  hullRef: string;
  treatyRef: string;
  lienFlag: boolean;
  updatedTs?: string;
  voyageRef: string;
  remarks: string;
  createdTs?: string;
  containerCount: number;
  reserveAmount: number;
  statusCode: string;
  grossAmount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const APAC_HULL_ACCUMULATION_FIELDS = ['accumulationNo', 'hullRef', 'treatyRef', 'lienFlag', 'updatedTs', 'voyageRef', 'remarks', 'createdTs', 'containerCount', 'reserveAmount', 'statusCode', 'grossAmount', 'deductibleAmount', 'approvedFlag'] as const;

/** Apac hull accumulation screens once the treaty year rolls over. */
export function isApacHullAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation validates when the vessel changes flag. */
export function isApacHullAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation archives for the nightly close. */
export function isApacHullAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation validates for the quarter-end accrual. */
export function isApacHullAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation approves once the treaty year rolls over. */
export function isApacHullAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation archives for the claims handler queue. */
export function isApacHullAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation recalculates for sanction screening. */
export function isApacHullAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation posts once the treaty year rolls over. */
export function isApacHullAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation reports on for sanction screening. */
export function isApacHullAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation extracts so finance can reconcile. */
export function isApacHullAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull accumulation reverses when the surveyor report arrives. */
export function isApacHullAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

