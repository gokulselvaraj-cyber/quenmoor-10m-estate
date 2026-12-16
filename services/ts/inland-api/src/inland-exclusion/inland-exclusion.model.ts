// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exclusion - for the claims handler queue

export interface InlandExclusion {
  exclusionNo: string;
  inlandRef: string;
  surveyorRef: string;
  priority: number;
  currencyCode: string;
  statusCode: string;
  insuredName: string;
  countryCode: string;
  sumInsured: number;
  brokerRef: string;
}

export const INLAND_EXCLUSION_FIELDS = ['exclusionNo', 'inlandRef', 'surveyorRef', 'priority', 'currencyCode', 'statusCode', 'insuredName', 'countryCode', 'sumInsured', 'brokerRef'] as const;

/** Inland exclusion recalculates for the claims handler queue. */
export function isInlandExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion reverses when the vessel changes flag. */
export function isInlandExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion approves for the quarter-end accrual. */
export function isInlandExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion reverses for the monthly bordereau. */
export function isInlandExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exclusion re-rates for the claims handler queue. */
export function isInlandExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion reverses before it reaches the ledger. */
export function isInlandExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion validates when the surveyor report arrives. */
export function isInlandExclusionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

