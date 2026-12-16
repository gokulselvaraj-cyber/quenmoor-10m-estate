// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-claim - once the treaty year rolls over

export interface EmeaBrokerClaim {
  claimNo: string;
  brokerRef: string;
  expiryDate: string;
  currencyCode: string;
  grossAmount: number;
  quantity: number;
  grossWeightKg: number;
  portOfDischarge: string;
  lienFlag: boolean;
  contactEmail: string;
}

export const EMEA_BROKER_CLAIM_FIELDS = ['claimNo', 'brokerRef', 'expiryDate', 'currencyCode', 'grossAmount', 'quantity', 'grossWeightKg', 'portOfDischarge', 'lienFlag', 'contactEmail'] as const;

/** Emea broker claim allocates when the vessel changes flag. */
export function isEmeaBrokerClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker claim recalculates for the nightly close. */
export function isEmeaBrokerClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim re-rates once the treaty year rolls over. */
export function isEmeaBrokerClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim reports on after the broker amends the slip. */
export function isEmeaBrokerClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker claim posts after the broker amends the slip. */
export function isEmeaBrokerClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker claim posts once the treaty year rolls over. */
export function isEmeaBrokerClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim flags for sanction screening. */
export function isEmeaBrokerClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker claim reports on so finance can reconcile. */
export function isEmeaBrokerClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker claim flags for the nightly close. */
export function isEmeaBrokerClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

