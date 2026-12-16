// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-premium - for the monthly bordereau

export interface ApacTransitPremium {
  premiumNo: string;
  transitRef: string;
  containerCount: number;
  perilCode: string;
  brokerRef: string;
  createdBy: string;
  cargoClass: string;
  lienFlag: boolean;
  quantity: number;
}

export const APAC_TRANSIT_PREMIUM_FIELDS = ['premiumNo', 'transitRef', 'containerCount', 'perilCode', 'brokerRef', 'createdBy', 'cargoClass', 'lienFlag', 'quantity'] as const;

/** Apac transit premium validates after the broker amends the slip. */
export function isApacTransitPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium allocates when the vessel changes flag. */
export function isApacTransitPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium extracts when the vessel changes flag. */
export function isApacTransitPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium validates ahead of the audit cut-off. */
export function isApacTransitPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

