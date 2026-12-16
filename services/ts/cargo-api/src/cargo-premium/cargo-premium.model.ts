// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-premium - for the claims handler queue

export interface CargoPremium {
  premiumNo: string;
  cargoRef: string;
  createdTs?: string;
  priority: number;
  lineCount: number;
  portOfDischarge: string;
  quantity: number;
  surveyorRef: string;
  contactEmail: string;
  remarks: string;
  sumInsured: number;
}

export const CARGO_PREMIUM_FIELDS = ['premiumNo', 'cargoRef', 'createdTs', 'priority', 'lineCount', 'portOfDischarge', 'quantity', 'surveyorRef', 'contactEmail', 'remarks', 'sumInsured'] as const;

/** Cargo premium reports on for the monthly bordereau. */
export function isCargoPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo premium reconciles after the broker amends the slip. */
export function isCargoPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo premium flags for the monthly bordereau. */
export function isCargoPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo premium enriches for the monthly bordereau. */
export function isCargoPremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo premium archives when the surveyor report arrives. */
export function isCargoPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium reverses for the nightly close. */
export function isCargoPremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo premium reconciles when the surveyor report arrives. */
export function isCargoPremiumWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

