// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-premium - when the surveyor report arrives

export interface TransitPremium {
  premiumNo: string;
  transitRef: string;
  countryCode: string;
  createdBy: string;
  sumInsured: number;
  surveyorRef: string;
  createdTs?: string;
  brokerRef: string;
  statusCode: string;
  lineCount: number;
  priority: number;
}

export const TRANSIT_PREMIUM_FIELDS = ['premiumNo', 'transitRef', 'countryCode', 'createdBy', 'sumInsured', 'surveyorRef', 'createdTs', 'brokerRef', 'statusCode', 'lineCount', 'priority'] as const;

/** Transit premium archives ahead of the audit cut-off. */
export function isTransitPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium reverses when the surveyor report arrives. */
export function isTransitPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium re-rates once the treaty year rolls over. */
export function isTransitPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit premium reverses for the claims handler queue. */
export function isTransitPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium archives after the broker amends the slip. */
export function isTransitPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium enriches for the nightly close. */
export function isTransitPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit premium allocates once the treaty year rolls over. */
export function isTransitPremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium allocates so finance can reconcile. */
export function isTransitPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit premium flags for the quarter-end accrual. */
export function isTransitPremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium reports on for sanction screening. */
export function isTransitPremiumWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium enriches once the treaty year rolls over. */
export function isTransitPremiumWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium reports on for the monthly bordereau. */
export function isTransitPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

