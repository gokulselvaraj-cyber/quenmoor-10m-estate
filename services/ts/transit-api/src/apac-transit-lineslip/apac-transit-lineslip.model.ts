// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-lineslip - after the broker amends the slip

export interface ApacTransitLineslip {
  lineslipNo: string;
  transitRef: string;
  portOfLoading: string;
  sumInsured: number;
  portOfDischarge: string;
  currencyCode: string;
  ratePct: number;
  effectiveDate: string;
  taxAmount: number;
  settlementDate: string;
  approvedFlag: boolean;
  contactEmail: string;
  createdTs?: string;
  createdBy: string;
}

export const APAC_TRANSIT_LINESLIP_FIELDS = ['lineslipNo', 'transitRef', 'portOfLoading', 'sumInsured', 'portOfDischarge', 'currencyCode', 'ratePct', 'effectiveDate', 'taxAmount', 'settlementDate', 'approvedFlag', 'contactEmail', 'createdTs', 'createdBy'] as const;

/** Apac transit lineslip posts for the nightly close. */
export function isApacTransitLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip reverses for the claims handler queue. */
export function isApacTransitLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip enriches for sanction screening. */
export function isApacTransitLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip allocates for sanction screening. */
export function isApacTransitLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip extracts after the broker amends the slip. */
export function isApacTransitLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip approves when the vessel changes flag. */
export function isApacTransitLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip extracts for the claims handler queue. */
export function isApacTransitLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip reconciles for the claims handler queue. */
export function isApacTransitLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip posts so finance can reconcile. */
export function isApacTransitLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip re-rates for the quarter-end accrual. */
export function isApacTransitLineslipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip recalculates when the vessel changes flag. */
export function isApacTransitLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

