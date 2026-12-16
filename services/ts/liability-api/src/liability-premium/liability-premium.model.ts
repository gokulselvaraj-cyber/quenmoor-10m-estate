// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-premium - after the broker amends the slip

export interface LiabilityPremium {
  premiumNo: string;
  liabilityRef: string;
  treatyRef: string;
  priority: number;
  portOfLoading: string;
  voyageRef: string;
  grossWeightKg: number;
  contactEmail: string;
  lineCount: number;
  createdBy: string;
  brokerRef: string;
  cancelledFlag: boolean;
}

export const LIABILITY_PREMIUM_FIELDS = ['premiumNo', 'liabilityRef', 'treatyRef', 'priority', 'portOfLoading', 'voyageRef', 'grossWeightKg', 'contactEmail', 'lineCount', 'createdBy', 'brokerRef', 'cancelledFlag'] as const;

/** Liability premium extracts for the monthly bordereau. */
export function isLiabilityPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium flags before it reaches the ledger. */
export function isLiabilityPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium enriches ahead of the audit cut-off. */
export function isLiabilityPremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium enriches for sanction screening. */
export function isLiabilityPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium allocates when the vessel changes flag. */
export function isLiabilityPremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium flags before it reaches the ledger. */
export function isLiabilityPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

