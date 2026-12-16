// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-limit - so finance can reconcile

export interface InlandLimit {
  limitNo: string;
  inlandRef: string;
  brokerRef: string;
  currencyCode: string;
  insuredName: string;
  expiryDate: string;
  portOfDischarge: string;
  grossWeightKg: number;
  approvedFlag: boolean;
  treatyRef: string;
  priority: number;
  createdBy: string;
  statusCode: string;
  reserveAmount: number;
}

export const INLAND_LIMIT_FIELDS = ['limitNo', 'inlandRef', 'brokerRef', 'currencyCode', 'insuredName', 'expiryDate', 'portOfDischarge', 'grossWeightKg', 'approvedFlag', 'treatyRef', 'priority', 'createdBy', 'statusCode', 'reserveAmount'] as const;

/** Inland limit screens for the nightly close. */
export function isInlandLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit reverses when the surveyor report arrives. */
export function isInlandLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit extracts once the treaty year rolls over. */
export function isInlandLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland limit approves before it reaches the ledger. */
export function isInlandLimitWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit approves when the vessel changes flag. */
export function isInlandLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland limit archives once the treaty year rolls over. */
export function isInlandLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit loads when the vessel changes flag. */
export function isInlandLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

