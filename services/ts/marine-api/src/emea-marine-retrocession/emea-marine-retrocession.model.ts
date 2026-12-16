// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-retrocession - after the broker amends the slip

export interface EmeaMarineRetrocession {
  retrocessionNo: string;
  marineRef: string;
  createdTs?: string;
  settlementDate: string;
  treatyRef: string;
  contactEmail: string;
  currencyCode: string;
  grossAmount: number;
  ratePct: number;
}

export const EMEA_MARINE_RETROCESSION_FIELDS = ['retrocessionNo', 'marineRef', 'createdTs', 'settlementDate', 'treatyRef', 'contactEmail', 'currencyCode', 'grossAmount', 'ratePct'] as const;

/** Emea marine retrocession reports on so finance can reconcile. */
export function isEmeaMarineRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession reconciles when the vessel changes flag. */
export function isEmeaMarineRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession archives once the treaty year rolls over. */
export function isEmeaMarineRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession allocates before it reaches the ledger. */
export function isEmeaMarineRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession approves when the vessel changes flag. */
export function isEmeaMarineRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession archives for the nightly close. */
export function isEmeaMarineRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession flags for sanction screening. */
export function isEmeaMarineRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

