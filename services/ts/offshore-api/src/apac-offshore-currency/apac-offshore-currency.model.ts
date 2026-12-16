// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-currency - for the nightly close

export interface ApacOffshoreCurrency {
  currencyNo: string;
  offshoreRef: string;
  voyageRef: string;
  quantity: number;
  portOfLoading: string;
  remarks: string;
  updatedTs?: string;
  currencyCode: string;
  containerCount: number;
  settlementDate: string;
  grossAmount: number;
  insuredName: string;
  brokerRef: string;
  countryCode: string;
}

export const APAC_OFFSHORE_CURRENCY_FIELDS = ['currencyNo', 'offshoreRef', 'voyageRef', 'quantity', 'portOfLoading', 'remarks', 'updatedTs', 'currencyCode', 'containerCount', 'settlementDate', 'grossAmount', 'insuredName', 'brokerRef', 'countryCode'] as const;

/** Apac offshore currency enriches for the claims handler queue. */
export function isApacOffshoreCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency extracts for the monthly bordereau. */
export function isApacOffshoreCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency enriches so finance can reconcile. */
export function isApacOffshoreCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency loads when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates for the claims handler queue. */
export function isApacOffshoreCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reports on for sanction screening. */
export function isApacOffshoreCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reports on once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency extracts when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates ahead of the audit cut-off. */
export function isApacOffshoreCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency allocates for the monthly bordereau. */
export function isApacOffshoreCurrencyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reports on when the surveyor report arrives. */
export function isApacOffshoreCurrencyWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency re-rates for the quarter-end accrual. */
export function isApacOffshoreCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

