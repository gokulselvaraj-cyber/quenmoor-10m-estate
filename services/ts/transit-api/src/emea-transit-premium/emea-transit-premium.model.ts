// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-premium - for the claims handler queue

export interface EmeaTransitPremium {
  premiumNo: string;
  transitRef: string;
  sumInsured: number;
  grossAmount: number;
  grossWeightKg: number;
  updatedTs?: string;
  vesselName: string;
  priority: number;
  deductibleAmount: number;
}

export const EMEA_TRANSIT_PREMIUM_FIELDS = ['premiumNo', 'transitRef', 'sumInsured', 'grossAmount', 'grossWeightKg', 'updatedTs', 'vesselName', 'priority', 'deductibleAmount'] as const;

/** Emea transit premium approves for the monthly bordereau. */
export function isEmeaTransitPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium enriches before it reaches the ledger. */
export function isEmeaTransitPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium allocates so finance can reconcile. */
export function isEmeaTransitPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit premium enriches for the claims handler queue. */
export function isEmeaTransitPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

