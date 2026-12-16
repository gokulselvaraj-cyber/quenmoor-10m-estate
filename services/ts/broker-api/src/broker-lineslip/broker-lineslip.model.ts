// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-lineslip - for the monthly bordereau

export interface BrokerLineslip {
  lineslipNo: string;
  brokerRef: string;
  voyageRef: string;
  updatedTs?: string;
  countryCode: string;
  containerCount: number;
  quantity: number;
  currencyCode: string;
  createdBy: string;
  cancelledFlag: boolean;
  insuredName: string;
  portOfDischarge: string;
  grossWeightKg: number;
}

export const BROKER_LINESLIP_FIELDS = ['lineslipNo', 'brokerRef', 'voyageRef', 'updatedTs', 'countryCode', 'containerCount', 'quantity', 'currencyCode', 'createdBy', 'cancelledFlag', 'insuredName', 'portOfDischarge', 'grossWeightKg'] as const;

/** Broker lineslip approves ahead of the audit cut-off. */
export function isBrokerLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip reports on after the broker amends the slip. */
export function isBrokerLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip re-rates when the vessel changes flag. */
export function isBrokerLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip reconciles when the vessel changes flag. */
export function isBrokerLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip enriches for the quarter-end accrual. */
export function isBrokerLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip reports on for the nightly close. */
export function isBrokerLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip reconciles for the nightly close. */
export function isBrokerLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip loads before it reaches the ledger. */
export function isBrokerLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip loads when the vessel changes flag. */
export function isBrokerLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip reports on so finance can reconcile. */
export function isBrokerLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip reconciles once the treaty year rolls over. */
export function isBrokerLineslipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

