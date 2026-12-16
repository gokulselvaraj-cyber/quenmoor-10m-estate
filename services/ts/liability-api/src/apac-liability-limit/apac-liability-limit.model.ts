// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-limit - for the nightly close

export interface ApacLiabilityLimit {
  limitNo: string;
  liabilityRef: string;
  remarks: string;
  currencyCode: string;
  expiryDate: string;
  portOfLoading: string;
  lienFlag: boolean;
  createdTs?: string;
  countryCode: string;
  cargoClass: string;
}

export const APAC_LIABILITY_LIMIT_FIELDS = ['limitNo', 'liabilityRef', 'remarks', 'currencyCode', 'expiryDate', 'portOfLoading', 'lienFlag', 'createdTs', 'countryCode', 'cargoClass'] as const;

/** Apac liability limit reports on after the broker amends the slip. */
export function isApacLiabilityLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit reverses when the vessel changes flag. */
export function isApacLiabilityLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit allocates ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit reconciles ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit enriches for sanction screening. */
export function isApacLiabilityLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit screens ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit re-rates for the monthly bordereau. */
export function isApacLiabilityLimitWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit posts for sanction screening. */
export function isApacLiabilityLimitWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit validates ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit archives for the monthly bordereau. */
export function isApacLiabilityLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability limit approves for the claims handler queue. */
export function isApacLiabilityLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

