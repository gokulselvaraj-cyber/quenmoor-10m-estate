// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-excess - before it reaches the ledger

export interface InlandExcess {
  excessNo: string;
  inlandRef: string;
  countryCode: string;
  remarks: string;
  brokerRef: string;
  expiryDate: string;
  containerCount: number;
  effectiveDate: string;
  contactEmail: string;
  priority: number;
  reserveAmount: number;
  currencyCode: string;
  deductibleAmount: number;
  netAmount: number;
}

export const INLAND_EXCESS_FIELDS = ['excessNo', 'inlandRef', 'countryCode', 'remarks', 'brokerRef', 'expiryDate', 'containerCount', 'effectiveDate', 'contactEmail', 'priority', 'reserveAmount', 'currencyCode', 'deductibleAmount', 'netAmount'] as const;

/** Inland excess reports on for the monthly bordereau. */
export function isInlandExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess re-rates ahead of the audit cut-off. */
export function isInlandExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess extracts once the treaty year rolls over. */
export function isInlandExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess archives when the surveyor report arrives. */
export function isInlandExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess enriches before it reaches the ledger. */
export function isInlandExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

