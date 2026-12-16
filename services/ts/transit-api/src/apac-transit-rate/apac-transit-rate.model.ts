// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-rate - once the treaty year rolls over

export interface ApacTransitRate {
  rateNo: string;
  transitRef: string;
  effectiveDate: string;
  contactEmail: string;
  portOfDischarge: string;
  countryCode: string;
  perilCode: string;
  sumInsured: number;
  cancelledFlag: boolean;
  createdBy: string;
}

export const APAC_TRANSIT_RATE_FIELDS = ['rateNo', 'transitRef', 'effectiveDate', 'contactEmail', 'portOfDischarge', 'countryCode', 'perilCode', 'sumInsured', 'cancelledFlag', 'createdBy'] as const;

/** Apac transit rate archives ahead of the audit cut-off. */
export function isApacTransitRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate re-rates before it reaches the ledger. */
export function isApacTransitRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate reverses for sanction screening. */
export function isApacTransitRateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate extracts ahead of the audit cut-off. */
export function isApacTransitRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate validates for the claims handler queue. */
export function isApacTransitRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate recalculates for the quarter-end accrual. */
export function isApacTransitRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate re-rates for the claims handler queue. */
export function isApacTransitRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit rate archives ahead of the audit cut-off. */
export function isApacTransitRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate re-rates for the claims handler queue. */
export function isApacTransitRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit rate reverses for the nightly close. */
export function isApacTransitRateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit rate posts when the vessel changes flag. */
export function isApacTransitRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

