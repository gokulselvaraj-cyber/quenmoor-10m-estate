// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-premium - for the nightly close

export interface EmeaBrokerPremium {
  premiumNo: string;
  brokerRef: string;
  lineCount: number;
  taxAmount: number;
  treatyRef: string;
  portOfLoading: string;
  lienFlag: boolean;
  quantity: number;
  reserveAmount: number;
}

export const EMEA_BROKER_PREMIUM_FIELDS = ['premiumNo', 'brokerRef', 'lineCount', 'taxAmount', 'treatyRef', 'portOfLoading', 'lienFlag', 'quantity', 'reserveAmount'] as const;

/** Emea broker premium reconciles for the claims handler queue. */
export function isEmeaBrokerPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium re-rates for the monthly bordereau. */
export function isEmeaBrokerPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker premium loads for the monthly bordereau. */
export function isEmeaBrokerPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium re-rates ahead of the audit cut-off. */
export function isEmeaBrokerPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker premium recalculates so finance can reconcile. */
export function isEmeaBrokerPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium re-rates before it reaches the ledger. */
export function isEmeaBrokerPremiumWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium approves for the nightly close. */
export function isEmeaBrokerPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker premium enriches for the claims handler queue. */
export function isEmeaBrokerPremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium screens before it reaches the ledger. */
export function isEmeaBrokerPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium re-rates so finance can reconcile. */
export function isEmeaBrokerPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker premium flags for the monthly bordereau. */
export function isEmeaBrokerPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium enriches when the surveyor report arrives. */
export function isEmeaBrokerPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

