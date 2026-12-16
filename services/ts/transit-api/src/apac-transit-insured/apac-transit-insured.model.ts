// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-insured - for the monthly bordereau

export interface ApacTransitInsured {
  insuredNo: string;
  transitRef: string;
  insuredName: string;
  ratePct: number;
  taxAmount: number;
  netAmount: number;
  currencyCode: string;
  vesselName: string;
  brokerRef: string;
}

export const APAC_TRANSIT_INSURED_FIELDS = ['insuredNo', 'transitRef', 'insuredName', 'ratePct', 'taxAmount', 'netAmount', 'currencyCode', 'vesselName', 'brokerRef'] as const;

/** Apac transit insured reports on before it reaches the ledger. */
export function isApacTransitInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured archives after the broker amends the slip. */
export function isApacTransitInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit insured reports on for the claims handler queue. */
export function isApacTransitInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit insured enriches before it reaches the ledger. */
export function isApacTransitInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit insured loads after the broker amends the slip. */
export function isApacTransitInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

