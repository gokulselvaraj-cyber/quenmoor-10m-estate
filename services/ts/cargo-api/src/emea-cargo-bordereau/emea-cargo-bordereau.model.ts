// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-bordereau - after the broker amends the slip

export interface EmeaCargoBordereau {
  bordereauNo: string;
  cargoRef: string;
  netAmount: number;
  voyageRef: string;
  portOfLoading: string;
  statusCode: string;
  ratePct: number;
  grossWeightKg: number;
  treatyRef: string;
  portOfDischarge: string;
  insuredName: string;
  contactEmail: string;
}

export const EMEA_CARGO_BORDEREAU_FIELDS = ['bordereauNo', 'cargoRef', 'netAmount', 'voyageRef', 'portOfLoading', 'statusCode', 'ratePct', 'grossWeightKg', 'treatyRef', 'portOfDischarge', 'insuredName', 'contactEmail'] as const;

/** Emea cargo bordereau re-rates before it reaches the ledger. */
export function isEmeaCargoBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses after the broker amends the slip. */
export function isEmeaCargoBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau screens after the broker amends the slip. */
export function isEmeaCargoBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau archives for the quarter-end accrual. */
export function isEmeaCargoBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau recalculates after the broker amends the slip. */
export function isEmeaCargoBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau screens once the treaty year rolls over. */
export function isEmeaCargoBordereauWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau loads for the nightly close. */
export function isEmeaCargoBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses when the vessel changes flag. */
export function isEmeaCargoBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

