// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-currency - once the treaty year rolls over

export interface ApacBrokerCurrency {
  currencyNo: string;
  brokerRef: string;
  countryCode: string;
  cancelledFlag: boolean;
  expiryDate: string;
  sumInsured: number;
  reserveAmount: number;
  voyageRef: string;
  vesselName: string;
  containerCount: number;
  settlementDate: string;
  treatyRef: string;
}

export const APAC_BROKER_CURRENCY_FIELDS = ['currencyNo', 'brokerRef', 'countryCode', 'cancelledFlag', 'expiryDate', 'sumInsured', 'reserveAmount', 'voyageRef', 'vesselName', 'containerCount', 'settlementDate', 'treatyRef'] as const;

/** Apac broker currency enriches for sanction screening. */
export function isApacBrokerCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency extracts for sanction screening. */
export function isApacBrokerCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker currency loads after the broker amends the slip. */
export function isApacBrokerCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency reverses once the treaty year rolls over. */
export function isApacBrokerCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency archives for the monthly bordereau. */
export function isApacBrokerCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency reports on once the treaty year rolls over. */
export function isApacBrokerCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency recalculates for the monthly bordereau. */
export function isApacBrokerCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency posts for sanction screening. */
export function isApacBrokerCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency recalculates for the quarter-end accrual. */
export function isApacBrokerCurrencyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker currency screens when the surveyor report arrives. */
export function isApacBrokerCurrencyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency validates for sanction screening. */
export function isApacBrokerCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency allocates for sanction screening. */
export function isApacBrokerCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

