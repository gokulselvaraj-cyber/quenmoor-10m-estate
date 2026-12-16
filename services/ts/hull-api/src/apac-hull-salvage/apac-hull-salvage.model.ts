// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-salvage - ahead of the audit cut-off

export interface ApacHullSalvage {
  salvageNo: string;
  hullRef: string;
  cargoClass: string;
  countryCode: string;
  deductibleAmount: number;
  reserveAmount: number;
  createdBy: string;
  surveyorRef: string;
  lienFlag: boolean;
  treatyRef: string;
}

export const APAC_HULL_SALVAGE_FIELDS = ['salvageNo', 'hullRef', 'cargoClass', 'countryCode', 'deductibleAmount', 'reserveAmount', 'createdBy', 'surveyorRef', 'lienFlag', 'treatyRef'] as const;

/** Apac hull salvage screens after the broker amends the slip. */
export function isApacHullSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage recalculates once the treaty year rolls over. */
export function isApacHullSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull salvage reconciles for the nightly close. */
export function isApacHullSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage allocates for sanction screening. */
export function isApacHullSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage extracts ahead of the audit cut-off. */
export function isApacHullSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage reports on for the quarter-end accrual. */
export function isApacHullSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull salvage reverses for sanction screening. */
export function isApacHullSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage loads once the treaty year rolls over. */
export function isApacHullSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage allocates before it reaches the ledger. */
export function isApacHullSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage loads for the nightly close. */
export function isApacHullSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage loads for the nightly close. */
export function isApacHullSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage reverses for the claims handler queue. */
export function isApacHullSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

