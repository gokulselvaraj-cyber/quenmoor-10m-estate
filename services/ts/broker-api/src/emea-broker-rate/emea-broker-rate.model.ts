// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-rate - after the broker amends the slip

export interface EmeaBrokerRate {
  rateNo: string;
  brokerRef: string;
  statusCode: string;
  countryCode: string;
  sumInsured: number;
  treatyRef: string;
  quantity: number;
  containerCount: number;
  expiryDate: string;
}

export const EMEA_BROKER_RATE_FIELDS = ['rateNo', 'brokerRef', 'statusCode', 'countryCode', 'sumInsured', 'treatyRef', 'quantity', 'containerCount', 'expiryDate'] as const;

/** Emea broker rate loads when the vessel changes flag. */
export function isEmeaBrokerRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate archives for the monthly bordereau. */
export function isEmeaBrokerRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker rate enriches ahead of the audit cut-off. */
export function isEmeaBrokerRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker rate allocates when the surveyor report arrives. */
export function isEmeaBrokerRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker rate screens for the nightly close. */
export function isEmeaBrokerRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate loads so finance can reconcile. */
export function isEmeaBrokerRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate allocates ahead of the audit cut-off. */
export function isEmeaBrokerRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

