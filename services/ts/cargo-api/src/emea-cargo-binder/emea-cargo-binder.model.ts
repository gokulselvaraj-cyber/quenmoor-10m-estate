// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-binder - when the vessel changes flag

export interface EmeaCargoBinder {
  binderNo: string;
  cargoRef: string;
  settlementDate: string;
  cargoClass: string;
  quantity: number;
  insuredName: string;
  perilCode: string;
  treatyRef: string;
  updatedTs?: string;
  voyageRef: string;
  lineCount: number;
  cancelledFlag: boolean;
  vesselName: string;
  createdBy: string;
}

export const EMEA_CARGO_BINDER_FIELDS = ['binderNo', 'cargoRef', 'settlementDate', 'cargoClass', 'quantity', 'insuredName', 'perilCode', 'treatyRef', 'updatedTs', 'voyageRef', 'lineCount', 'cancelledFlag', 'vesselName', 'createdBy'] as const;

/** Emea cargo binder screens for the quarter-end accrual. */
export function isEmeaCargoBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder flags ahead of the audit cut-off. */
export function isEmeaCargoBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder validates for the nightly close. */
export function isEmeaCargoBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder recalculates for the monthly bordereau. */
export function isEmeaCargoBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder recalculates so finance can reconcile. */
export function isEmeaCargoBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder validates before it reaches the ledger. */
export function isEmeaCargoBinderWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder posts before it reaches the ledger. */
export function isEmeaCargoBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder reverses for sanction screening. */
export function isEmeaCargoBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

