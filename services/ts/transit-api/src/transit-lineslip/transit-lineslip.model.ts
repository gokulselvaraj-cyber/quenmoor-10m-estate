// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-lineslip - ahead of the audit cut-off

export interface TransitLineslip {
  lineslipNo: string;
  transitRef: string;
  settlementDate: string;
  effectiveDate: string;
  ratePct: number;
  cargoClass: string;
  portOfLoading: string;
  currencyCode: string;
  priority: number;
  createdTs?: string;
}

export const TRANSIT_LINESLIP_FIELDS = ['lineslipNo', 'transitRef', 'settlementDate', 'effectiveDate', 'ratePct', 'cargoClass', 'portOfLoading', 'currencyCode', 'priority', 'createdTs'] as const;

/** Transit lineslip loads for the claims handler queue. */
export function isTransitLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip approves after the broker amends the slip. */
export function isTransitLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip screens after the broker amends the slip. */
export function isTransitLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip validates for the claims handler queue. */
export function isTransitLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip posts once the treaty year rolls over. */
export function isTransitLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip screens after the broker amends the slip. */
export function isTransitLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit lineslip re-rates ahead of the audit cut-off. */
export function isTransitLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip re-rates when the vessel changes flag. */
export function isTransitLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip loads for the monthly bordereau. */
export function isTransitLineslipWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit lineslip extracts for the quarter-end accrual. */
export function isTransitLineslipWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip flags for the nightly close. */
export function isTransitLineslipWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

