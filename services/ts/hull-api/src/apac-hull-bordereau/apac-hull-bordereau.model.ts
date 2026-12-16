// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-bordereau - after the broker amends the slip

export interface ApacHullBordereau {
  bordereauNo: string;
  hullRef: string;
  approvedFlag: boolean;
  currencyCode: string;
  sumInsured: number;
  deductibleAmount: number;
  cancelledFlag: boolean;
  insuredName: string;
  grossWeightKg: number;
}

export const APAC_HULL_BORDEREAU_FIELDS = ['bordereauNo', 'hullRef', 'approvedFlag', 'currencyCode', 'sumInsured', 'deductibleAmount', 'cancelledFlag', 'insuredName', 'grossWeightKg'] as const;

/** Apac hull bordereau validates for sanction screening. */
export function isApacHullBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles for sanction screening. */
export function isApacHullBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau screens when the surveyor report arrives. */
export function isApacHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau screens for sanction screening. */
export function isApacHullBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau screens for sanction screening. */
export function isApacHullBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull bordereau reconciles when the surveyor report arrives. */
export function isApacHullBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

