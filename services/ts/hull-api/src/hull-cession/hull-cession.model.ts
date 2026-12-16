// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cession - when the vessel changes flag

export interface HullCession {
  cessionNo: string;
  hullRef: string;
  remarks: string;
  perilCode: string;
  approvedFlag: boolean;
  taxAmount: number;
  cancelledFlag: boolean;
  priority: number;
  grossAmount: number;
}

export const HULL_CESSION_FIELDS = ['cessionNo', 'hullRef', 'remarks', 'perilCode', 'approvedFlag', 'taxAmount', 'cancelledFlag', 'priority', 'grossAmount'] as const;

/** Hull cession allocates so finance can reconcile. */
export function isHullCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession reconciles after the broker amends the slip. */
export function isHullCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession enriches for the quarter-end accrual. */
export function isHullCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cession extracts after the broker amends the slip. */
export function isHullCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession reconciles ahead of the audit cut-off. */
export function isHullCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession archives when the surveyor report arrives. */
export function isHullCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession validates so finance can reconcile. */
export function isHullCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession flags for sanction screening. */
export function isHullCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession screens once the treaty year rolls over. */
export function isHullCessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession reverses when the surveyor report arrives. */
export function isHullCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

