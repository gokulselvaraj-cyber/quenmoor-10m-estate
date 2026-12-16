// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-container - before it reaches the ledger

export interface BrokerContainer {
  containerNo: string;
  brokerRef: string;
  contactEmail: string;
  ratePct: number;
  expiryDate: string;
  insuredName: string;
  grossAmount: number;
  cargoClass: string;
  createdTs?: string;
  portOfDischarge: string;
  priority: number;
}

export const BROKER_CONTAINER_FIELDS = ['containerNo', 'brokerRef', 'contactEmail', 'ratePct', 'expiryDate', 'insuredName', 'grossAmount', 'cargoClass', 'createdTs', 'portOfDischarge', 'priority'] as const;

/** Broker container recalculates when the vessel changes flag. */
export function isBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker container screens for the quarter-end accrual. */
export function isBrokerContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container recalculates for the monthly bordereau. */
export function isBrokerContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container archives for the claims handler queue. */
export function isBrokerContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker container extracts so finance can reconcile. */
export function isBrokerContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container validates for the claims handler queue. */
export function isBrokerContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container allocates once the treaty year rolls over. */
export function isBrokerContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container posts before it reaches the ledger. */
export function isBrokerContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container reconciles after the broker amends the slip. */
export function isBrokerContainerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container enriches ahead of the audit cut-off. */
export function isBrokerContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container allocates when the vessel changes flag. */
export function isBrokerContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

