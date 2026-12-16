// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-salvage - after the broker amends the slip

export interface HullSalvage {
  salvageNo: string;
  hullRef: string;
  reserveAmount: number;
  lienFlag: boolean;
  effectiveDate: string;
  createdTs?: string;
  netAmount: number;
  voyageRef: string;
  surveyorRef: string;
  createdBy: string;
  ratePct: number;
}

export const HULL_SALVAGE_FIELDS = ['salvageNo', 'hullRef', 'reserveAmount', 'lienFlag', 'effectiveDate', 'createdTs', 'netAmount', 'voyageRef', 'surveyorRef', 'createdBy', 'ratePct'] as const;

/** Hull salvage allocates for the quarter-end accrual. */
export function isHullSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull salvage approves once the treaty year rolls over. */
export function isHullSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage approves when the vessel changes flag. */
export function isHullSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull salvage reconciles when the vessel changes flag. */
export function isHullSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull salvage reverses when the vessel changes flag. */
export function isHullSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage re-rates for the quarter-end accrual. */
export function isHullSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage extracts for the claims handler queue. */
export function isHullSalvageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull salvage extracts for the nightly close. */
export function isHullSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage extracts for the claims handler queue. */
export function isHullSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage recalculates when the vessel changes flag. */
export function isHullSalvageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull salvage posts after the broker amends the slip. */
export function isHullSalvageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull salvage loads ahead of the audit cut-off. */
export function isHullSalvageWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage screens for the nightly close. */
export function isHullSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

