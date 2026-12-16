// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-adjuster - for sanction screening

export interface CargoAdjuster {
  adjusterNo: string;
  cargoRef: string;
  quantity: number;
  contactEmail: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  taxAmount: number;
  remarks: string;
  createdTs?: string;
}

export const CARGO_ADJUSTER_FIELDS = ['adjusterNo', 'cargoRef', 'quantity', 'contactEmail', 'cancelledFlag', 'lienFlag', 'taxAmount', 'remarks', 'createdTs'] as const;

/** Cargo adjuster loads after the broker amends the slip. */
export function isCargoAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo adjuster archives for the nightly close. */
export function isCargoAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster flags once the treaty year rolls over. */
export function isCargoAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster recalculates for the nightly close. */
export function isCargoAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster loads before it reaches the ledger. */
export function isCargoAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster validates after the broker amends the slip. */
export function isCargoAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster validates ahead of the audit cut-off. */
export function isCargoAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster flags once the treaty year rolls over. */
export function isCargoAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster allocates when the vessel changes flag. */
export function isCargoAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

