// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-adjuster - ahead of the audit cut-off

export interface ApacCargoAdjuster {
  adjusterNo: string;
  cargoRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  perilCode: string;
  portOfLoading: string;
  reserveAmount: number;
  priority: number;
  ratePct: number;
  taxAmount: number;
  deductibleAmount: number;
  sumInsured: number;
}

export const APAC_CARGO_ADJUSTER_FIELDS = ['adjusterNo', 'cargoRef', 'approvedFlag', 'createdTs', 'perilCode', 'portOfLoading', 'reserveAmount', 'priority', 'ratePct', 'taxAmount', 'deductibleAmount', 'sumInsured'] as const;

/** Apac cargo adjuster validates for sanction screening. */
export function isApacCargoAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster reports on for the nightly close. */
export function isApacCargoAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster recalculates so finance can reconcile. */
export function isApacCargoAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster approves when the surveyor report arrives. */
export function isApacCargoAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster posts for the claims handler queue. */
export function isApacCargoAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster allocates once the treaty year rolls over. */
export function isApacCargoAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster extracts so finance can reconcile. */
export function isApacCargoAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

