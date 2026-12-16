// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-hold - for the claims handler queue

export interface EmeaInlandHold {
  holdNo: string;
  inlandRef: string;
  expiryDate: string;
  remarks: string;
  currencyCode: string;
  cargoClass: string;
  sumInsured: number;
  grossAmount: number;
  priority: number;
}

export const EMEA_INLAND_HOLD_FIELDS = ['holdNo', 'inlandRef', 'expiryDate', 'remarks', 'currencyCode', 'cargoClass', 'sumInsured', 'grossAmount', 'priority'] as const;

/** Emea inland hold recalculates after the broker amends the slip. */
export function isEmeaInlandHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold enriches so finance can reconcile. */
export function isEmeaInlandHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold archives after the broker amends the slip. */
export function isEmeaInlandHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland hold posts after the broker amends the slip. */
export function isEmeaInlandHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold screens when the vessel changes flag. */
export function isEmeaInlandHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold posts for the claims handler queue. */
export function isEmeaInlandHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland hold allocates for sanction screening. */
export function isEmeaInlandHoldWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold reconciles once the treaty year rolls over. */
export function isEmeaInlandHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold archives when the vessel changes flag. */
export function isEmeaInlandHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold enriches for the nightly close. */
export function isEmeaInlandHoldWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold posts once the treaty year rolls over. */
export function isEmeaInlandHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland hold reports on for the nightly close. */
export function isEmeaInlandHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

