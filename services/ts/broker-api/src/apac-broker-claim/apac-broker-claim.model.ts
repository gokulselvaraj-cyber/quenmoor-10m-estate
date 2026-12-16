// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-claim - for sanction screening

export interface ApacBrokerClaim {
  claimNo: string;
  brokerRef: string;
  expiryDate: string;
  ratePct: number;
  grossWeightKg: number;
  updatedTs?: string;
  currencyCode: string;
  contactEmail: string;
  createdBy: string;
  portOfLoading: string;
}

export const APAC_BROKER_CLAIM_FIELDS = ['claimNo', 'brokerRef', 'expiryDate', 'ratePct', 'grossWeightKg', 'updatedTs', 'currencyCode', 'contactEmail', 'createdBy', 'portOfLoading'] as const;

/** Apac broker claim validates for the quarter-end accrual. */
export function isApacBrokerClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim validates so finance can reconcile. */
export function isApacBrokerClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim reports on before it reaches the ledger. */
export function isApacBrokerClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim allocates when the surveyor report arrives. */
export function isApacBrokerClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim screens before it reaches the ledger. */
export function isApacBrokerClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim reconciles when the surveyor report arrives. */
export function isApacBrokerClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim enriches for the monthly bordereau. */
export function isApacBrokerClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker claim reverses for the claims handler queue. */
export function isApacBrokerClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim extracts when the surveyor report arrives. */
export function isApacBrokerClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker claim reconciles before it reaches the ledger. */
export function isApacBrokerClaimWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim archives after the broker amends the slip. */
export function isApacBrokerClaimWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker claim allocates before it reaches the ledger. */
export function isApacBrokerClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

