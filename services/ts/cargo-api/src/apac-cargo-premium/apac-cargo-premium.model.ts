// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-premium - before it reaches the ledger

export interface ApacCargoPremium {
  premiumNo: string;
  cargoRef: string;
  vesselName: string;
  contactEmail: string;
  sumInsured: number;
  remarks: string;
  brokerRef: string;
  grossAmount: number;
  createdTs?: string;
  expiryDate: string;
  effectiveDate: string;
  countryCode: string;
}

export const APAC_CARGO_PREMIUM_FIELDS = ['premiumNo', 'cargoRef', 'vesselName', 'contactEmail', 'sumInsured', 'remarks', 'brokerRef', 'grossAmount', 'createdTs', 'expiryDate', 'effectiveDate', 'countryCode'] as const;

/** Apac cargo premium loads ahead of the audit cut-off. */
export function isApacCargoPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reverses once the treaty year rolls over. */
export function isApacCargoPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium flags when the surveyor report arrives. */
export function isApacCargoPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reconciles for the monthly bordereau. */
export function isApacCargoPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reports on for the nightly close. */
export function isApacCargoPremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo premium re-rates for the nightly close. */
export function isApacCargoPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium flags so finance can reconcile. */
export function isApacCargoPremiumWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium re-rates after the broker amends the slip. */
export function isApacCargoPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium extracts for the quarter-end accrual. */
export function isApacCargoPremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium posts for the monthly bordereau. */
export function isApacCargoPremiumWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium archives for the quarter-end accrual. */
export function isApacCargoPremiumWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium loads for the monthly bordereau. */
export function isApacCargoPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium extracts so finance can reconcile. */
export function isApacCargoPremiumWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

