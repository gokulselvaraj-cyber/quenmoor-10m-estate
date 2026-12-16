// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-premium - when the vessel changes flag

export interface ApacBrokerPremium {
  premiumNo: string;
  brokerRef: string;
  grossWeightKg: number;
  quantity: number;
  createdBy: string;
  lineCount: number;
  createdTs?: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  countryCode: string;
  priority: number;
  surveyorRef: string;
  voyageRef: string;
}

export const APAC_BROKER_PREMIUM_FIELDS = ['premiumNo', 'brokerRef', 'grossWeightKg', 'quantity', 'createdBy', 'lineCount', 'createdTs', 'lienFlag', 'cancelledFlag', 'countryCode', 'priority', 'surveyorRef', 'voyageRef'] as const;

/** Apac broker premium reconciles for the quarter-end accrual. */
export function isApacBrokerPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker premium flags before it reaches the ledger. */
export function isApacBrokerPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium approves when the surveyor report arrives. */
export function isApacBrokerPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker premium recalculates for the nightly close. */
export function isApacBrokerPremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium validates for the quarter-end accrual. */
export function isApacBrokerPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium flags for the monthly bordereau. */
export function isApacBrokerPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium reconciles for the claims handler queue. */
export function isApacBrokerPremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

