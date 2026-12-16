// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-hold - for sanction screening

export interface ApacBrokerHold {
  holdNo: string;
  brokerRef: string;
  grossWeightKg: number;
  settlementDate: string;
  voyageRef: string;
  approvedFlag: boolean;
  countryCode: string;
  expiryDate: string;
  lineCount: number;
  effectiveDate: string;
  priority: number;
  currencyCode: string;
  cancelledFlag: boolean;
}

export const APAC_BROKER_HOLD_FIELDS = ['holdNo', 'brokerRef', 'grossWeightKg', 'settlementDate', 'voyageRef', 'approvedFlag', 'countryCode', 'expiryDate', 'lineCount', 'effectiveDate', 'priority', 'currencyCode', 'cancelledFlag'] as const;

/** Apac broker hold re-rates before it reaches the ledger. */
export function isApacBrokerHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold flags once the treaty year rolls over. */
export function isApacBrokerHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold reverses for the claims handler queue. */
export function isApacBrokerHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold flags before it reaches the ledger. */
export function isApacBrokerHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold recalculates once the treaty year rolls over. */
export function isApacBrokerHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold reverses when the surveyor report arrives. */
export function isApacBrokerHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold posts for the claims handler queue. */
export function isApacBrokerHoldWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles so finance can reconcile. */
export function isApacBrokerHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker hold extracts for the nightly close. */
export function isApacBrokerHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker hold archives for the quarter-end accrual. */
export function isApacBrokerHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles ahead of the audit cut-off. */
export function isApacBrokerHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker hold loads once the treaty year rolls over. */
export function isApacBrokerHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold re-rates before it reaches the ledger. */
export function isApacBrokerHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold reconciles after the broker amends the slip. */
export function isApacBrokerHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker hold reports on for the quarter-end accrual. */
export function isApacBrokerHoldWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

