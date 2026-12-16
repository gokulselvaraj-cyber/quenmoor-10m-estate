// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-retrocession - for the claims handler queue

export interface ApacMarineRetrocession {
  retrocessionNo: string;
  marineRef: string;
  createdTs?: string;
  effectiveDate: string;
  taxAmount: number;
  sumInsured: number;
  containerCount: number;
  countryCode: string;
  insuredName: string;
  portOfLoading: string;
  cancelledFlag: boolean;
}

export const APAC_MARINE_RETROCESSION_FIELDS = ['retrocessionNo', 'marineRef', 'createdTs', 'effectiveDate', 'taxAmount', 'sumInsured', 'containerCount', 'countryCode', 'insuredName', 'portOfLoading', 'cancelledFlag'] as const;

/** Apac marine retrocession validates for the claims handler queue. */
export function isApacMarineRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession re-rates once the treaty year rolls over. */
export function isApacMarineRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession approves for the nightly close. */
export function isApacMarineRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession validates for sanction screening. */
export function isApacMarineRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession recalculates after the broker amends the slip. */
export function isApacMarineRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession validates for sanction screening. */
export function isApacMarineRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reports on when the vessel changes flag. */
export function isApacMarineRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession reverses when the surveyor report arrives. */
export function isApacMarineRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession allocates before it reaches the ledger. */
export function isApacMarineRetrocessionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession recalculates for sanction screening. */
export function isApacMarineRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession enriches for sanction screening. */
export function isApacMarineRetrocessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

