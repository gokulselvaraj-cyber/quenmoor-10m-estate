// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-premium - for the nightly close

export interface ApacProjectPremium {
  premiumNo: string;
  projectRef: string;
  lienFlag: boolean;
  brokerRef: string;
  netAmount: number;
  cancelledFlag: boolean;
  cargoClass: string;
  updatedTs?: string;
  grossWeightKg: number;
  priority: number;
  ratePct: number;
  quantity: number;
}

export const APAC_PROJECT_PREMIUM_FIELDS = ['premiumNo', 'projectRef', 'lienFlag', 'brokerRef', 'netAmount', 'cancelledFlag', 'cargoClass', 'updatedTs', 'grossWeightKg', 'priority', 'ratePct', 'quantity'] as const;

/** Apac project premium reports on for the monthly bordereau. */
export function isApacProjectPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project premium loads when the vessel changes flag. */
export function isApacProjectPremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project premium archives when the surveyor report arrives. */
export function isApacProjectPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium loads for sanction screening. */
export function isApacProjectPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium enriches for the nightly close. */
export function isApacProjectPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

