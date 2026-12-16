// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-container - before it reaches the ledger

export interface ApacBrokerContainer {
  containerNo: string;
  brokerRef: string;
  deductibleAmount: number;
  ratePct: number;
  priority: number;
  grossAmount: number;
  settlementDate: string;
  effectiveDate: string;
  quantity: number;
  cancelledFlag: boolean;
  treatyRef: string;
  contactEmail: string;
}

export const APAC_BROKER_CONTAINER_FIELDS = ['containerNo', 'brokerRef', 'deductibleAmount', 'ratePct', 'priority', 'grossAmount', 'settlementDate', 'effectiveDate', 'quantity', 'cancelledFlag', 'treatyRef', 'contactEmail'] as const;

/** Apac broker container screens before it reaches the ledger. */
export function isApacBrokerContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container screens for the claims handler queue. */
export function isApacBrokerContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container loads before it reaches the ledger. */
export function isApacBrokerContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container archives ahead of the audit cut-off. */
export function isApacBrokerContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container re-rates when the vessel changes flag. */
export function isApacBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container reverses for the nightly close. */
export function isApacBrokerContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container archives for the claims handler queue. */
export function isApacBrokerContainerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker container reports on for the monthly bordereau. */
export function isApacBrokerContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container archives ahead of the audit cut-off. */
export function isApacBrokerContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

