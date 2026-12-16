// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-premium - after the broker amends the slip

export interface ApacMarinePremium {
  premiumNo: string;
  marineRef: string;
  approvedFlag: boolean;
  taxAmount: number;
  grossWeightKg: number;
  updatedTs?: string;
  createdBy: string;
  lienFlag: boolean;
  surveyorRef: string;
  effectiveDate: string;
  countryCode: string;
  createdTs?: string;
  priority: number;
  brokerRef: string;
}

export const APAC_MARINE_PREMIUM_FIELDS = ['premiumNo', 'marineRef', 'approvedFlag', 'taxAmount', 'grossWeightKg', 'updatedTs', 'createdBy', 'lienFlag', 'surveyorRef', 'effectiveDate', 'countryCode', 'createdTs', 'priority', 'brokerRef'] as const;

/** Apac marine premium validates before it reaches the ledger. */
export function isApacMarinePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium screens for the claims handler queue. */
export function isApacMarinePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium reports on before it reaches the ledger. */
export function isApacMarinePremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium re-rates for the quarter-end accrual. */
export function isApacMarinePremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium recalculates when the surveyor report arrives. */
export function isApacMarinePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium enriches when the surveyor report arrives. */
export function isApacMarinePremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium extracts for sanction screening. */
export function isApacMarinePremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium allocates for the monthly bordereau. */
export function isApacMarinePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium re-rates when the vessel changes flag. */
export function isApacMarinePremiumWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium loads for the monthly bordereau. */
export function isApacMarinePremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium approves for the monthly bordereau. */
export function isApacMarinePremiumWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium validates for sanction screening. */
export function isApacMarinePremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium extracts for the nightly close. */
export function isApacMarinePremiumWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium validates so finance can reconcile. */
export function isApacMarinePremiumWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

