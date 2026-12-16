// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-carrier - for the claims handler queue

export interface ApacOffshoreCarrier {
  carrierNo: string;
  offshoreRef: string;
  sumInsured: number;
  currencyCode: string;
  ratePct: number;
  countryCode: string;
  quantity: number;
  brokerRef: string;
  perilCode: string;
  cargoClass: string;
  statusCode: string;
  portOfLoading: string;
  settlementDate: string;
}

export const APAC_OFFSHORE_CARRIER_FIELDS = ['carrierNo', 'offshoreRef', 'sumInsured', 'currencyCode', 'ratePct', 'countryCode', 'quantity', 'brokerRef', 'perilCode', 'cargoClass', 'statusCode', 'portOfLoading', 'settlementDate'] as const;

/** Apac offshore carrier screens before it reaches the ledger. */
export function isApacOffshoreCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reports on so finance can reconcile. */
export function isApacOffshoreCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reconciles after the broker amends the slip. */
export function isApacOffshoreCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier enriches for sanction screening. */
export function isApacOffshoreCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reverses ahead of the audit cut-off. */
export function isApacOffshoreCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reports on for the quarter-end accrual. */
export function isApacOffshoreCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reports on for the monthly bordereau. */
export function isApacOffshoreCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

