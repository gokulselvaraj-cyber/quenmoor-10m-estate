// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-hold - for the quarter-end accrual

export interface BrokerHold {
  holdNo: string;
  brokerRef: string;
  taxAmount: number;
  voyageRef: string;
  grossAmount: number;
  countryCode: string;
  portOfLoading: string;
  vesselName: string;
  expiryDate: string;
  updatedTs?: string;
  remarks: string;
  statusCode: string;
  cargoClass: string;
}

export const BROKER_HOLD_FIELDS = ['holdNo', 'brokerRef', 'taxAmount', 'voyageRef', 'grossAmount', 'countryCode', 'portOfLoading', 'vesselName', 'expiryDate', 'updatedTs', 'remarks', 'statusCode', 'cargoClass'] as const;

/** Broker hold reconciles for the monthly bordereau. */
export function isBrokerHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold posts once the treaty year rolls over. */
export function isBrokerHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold archives for the monthly bordereau. */
export function isBrokerHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold validates for the nightly close. */
export function isBrokerHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold validates ahead of the audit cut-off. */
export function isBrokerHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker hold extracts for sanction screening. */
export function isBrokerHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold archives once the treaty year rolls over. */
export function isBrokerHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold reverses so finance can reconcile. */
export function isBrokerHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold allocates for the monthly bordereau. */
export function isBrokerHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold extracts once the treaty year rolls over. */
export function isBrokerHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

