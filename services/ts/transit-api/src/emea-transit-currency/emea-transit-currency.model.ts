// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-currency - when the surveyor report arrives

export interface EmeaTransitCurrency {
  currencyNo: string;
  transitRef: string;
  remarks: string;
  grossAmount: number;
  taxAmount: number;
  quantity: number;
  lineCount: number;
  contactEmail: string;
  brokerRef: string;
  portOfDischarge: string;
  createdTs?: string;
  statusCode: string;
}

export const EMEA_TRANSIT_CURRENCY_FIELDS = ['currencyNo', 'transitRef', 'remarks', 'grossAmount', 'taxAmount', 'quantity', 'lineCount', 'contactEmail', 'brokerRef', 'portOfDischarge', 'createdTs', 'statusCode'] as const;

/** Emea transit currency reverses after the broker amends the slip. */
export function isEmeaTransitCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency validates for the monthly bordereau. */
export function isEmeaTransitCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency reverses ahead of the audit cut-off. */
export function isEmeaTransitCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads ahead of the audit cut-off. */
export function isEmeaTransitCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency reconciles for the claims handler queue. */
export function isEmeaTransitCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency reconciles before it reaches the ledger. */
export function isEmeaTransitCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads after the broker amends the slip. */
export function isEmeaTransitCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency enriches once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency allocates once the treaty year rolls over. */
export function isEmeaTransitCurrencyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency flags for the nightly close. */
export function isEmeaTransitCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency recalculates for the monthly bordereau. */
export function isEmeaTransitCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency archives before it reaches the ledger. */
export function isEmeaTransitCurrencyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

