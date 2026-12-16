// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-salvage - after the broker amends the slip

export interface MarineSalvage {
  salvageNo: string;
  marineRef: string;
  statusCode: string;
  createdBy: string;
  lineCount: number;
  voyageRef: string;
  treatyRef: string;
  contactEmail: string;
  reserveAmount: number;
  lienFlag: boolean;
  priority: number;
  countryCode: string;
}

export const MARINE_SALVAGE_FIELDS = ['salvageNo', 'marineRef', 'statusCode', 'createdBy', 'lineCount', 'voyageRef', 'treatyRef', 'contactEmail', 'reserveAmount', 'lienFlag', 'priority', 'countryCode'] as const;

/** Marine salvage reports on after the broker amends the slip. */
export function isMarineSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage reverses before it reaches the ledger. */
export function isMarineSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage enriches before it reaches the ledger. */
export function isMarineSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage screens after the broker amends the slip. */
export function isMarineSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage loads for the quarter-end accrual. */
export function isMarineSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage reports on for the nightly close. */
export function isMarineSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage screens before it reaches the ledger. */
export function isMarineSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage recalculates for the claims handler queue. */
export function isMarineSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage approves for the claims handler queue. */
export function isMarineSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

