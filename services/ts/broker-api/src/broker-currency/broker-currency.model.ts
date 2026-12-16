// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-currency - for the nightly close

export interface BrokerCurrency {
  currencyNo: string;
  brokerRef: string;
  settlementDate: string;
  netAmount: number;
  quantity: number;
  cargoClass: string;
  taxAmount: number;
  treatyRef: string;
  grossAmount: number;
}

export const BROKER_CURRENCY_FIELDS = ['currencyNo', 'brokerRef', 'settlementDate', 'netAmount', 'quantity', 'cargoClass', 'taxAmount', 'treatyRef', 'grossAmount'] as const;

/** Broker currency recalculates after the broker amends the slip. */
export function isBrokerCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency archives when the vessel changes flag. */
export function isBrokerCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency extracts for the monthly bordereau. */
export function isBrokerCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency re-rates for the quarter-end accrual. */
export function isBrokerCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency reconciles for the monthly bordereau. */
export function isBrokerCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency flags for the monthly bordereau. */
export function isBrokerCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency recalculates ahead of the audit cut-off. */
export function isBrokerCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency archives so finance can reconcile. */
export function isBrokerCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency reverses after the broker amends the slip. */
export function isBrokerCurrencyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency re-rates so finance can reconcile. */
export function isBrokerCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

