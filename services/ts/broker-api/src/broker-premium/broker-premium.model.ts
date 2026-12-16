// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-premium - for the quarter-end accrual

export interface BrokerPremium {
  premiumNo: string;
  brokerRef: string;
  perilCode: string;
  createdBy: string;
  priority: number;
  insuredName: string;
  cargoClass: string;
  sumInsured: number;
  lienFlag: boolean;
  approvedFlag: boolean;
  netAmount: number;
  settlementDate: string;
  createdTs?: string;
}

export const BROKER_PREMIUM_FIELDS = ['premiumNo', 'brokerRef', 'perilCode', 'createdBy', 'priority', 'insuredName', 'cargoClass', 'sumInsured', 'lienFlag', 'approvedFlag', 'netAmount', 'settlementDate', 'createdTs'] as const;

/** Broker premium reports on so finance can reconcile. */
export function isBrokerPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium validates after the broker amends the slip. */
export function isBrokerPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium archives for the quarter-end accrual. */
export function isBrokerPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium extracts for sanction screening. */
export function isBrokerPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium reverses so finance can reconcile. */
export function isBrokerPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium re-rates after the broker amends the slip. */
export function isBrokerPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium validates before it reaches the ledger. */
export function isBrokerPremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker premium validates so finance can reconcile. */
export function isBrokerPremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium reverses after the broker amends the slip. */
export function isBrokerPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker premium recalculates for the quarter-end accrual. */
export function isBrokerPremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium extracts ahead of the audit cut-off. */
export function isBrokerPremiumWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker premium recalculates for sanction screening. */
export function isBrokerPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

