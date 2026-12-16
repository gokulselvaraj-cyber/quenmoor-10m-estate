// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-cession - when the surveyor report arrives

export interface ApacHullCession {
  cessionNo: string;
  hullRef: string;
  createdBy: string;
  reserveAmount: number;
  portOfLoading: string;
  netAmount: number;
  deductibleAmount: number;
  surveyorRef: string;
  perilCode: string;
  cargoClass: string;
  settlementDate: string;
  cancelledFlag: boolean;
  lineCount: number;
}

export const APAC_HULL_CESSION_FIELDS = ['cessionNo', 'hullRef', 'createdBy', 'reserveAmount', 'portOfLoading', 'netAmount', 'deductibleAmount', 'surveyorRef', 'perilCode', 'cargoClass', 'settlementDate', 'cancelledFlag', 'lineCount'] as const;

/** Apac hull cession recalculates when the surveyor report arrives. */
export function isApacHullCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull cession reports on when the vessel changes flag. */
export function isApacHullCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull cession archives for the quarter-end accrual. */
export function isApacHullCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession screens for sanction screening. */
export function isApacHullCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession archives so finance can reconcile. */
export function isApacHullCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull cession recalculates for sanction screening. */
export function isApacHullCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession approves ahead of the audit cut-off. */
export function isApacHullCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession reverses before it reaches the ledger. */
export function isApacHullCessionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession validates for the quarter-end accrual. */
export function isApacHullCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession flags for the claims handler queue. */
export function isApacHullCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

