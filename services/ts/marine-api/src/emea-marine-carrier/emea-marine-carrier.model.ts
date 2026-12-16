// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-carrier - after the broker amends the slip

export interface EmeaMarineCarrier {
  carrierNo: string;
  marineRef: string;
  containerCount: number;
  priority: number;
  deductibleAmount: number;
  netAmount: number;
  grossAmount: number;
  currencyCode: string;
  vesselName: string;
  settlementDate: string;
  insuredName: string;
  portOfDischarge: string;
  lienFlag: boolean;
}

export const EMEA_MARINE_CARRIER_FIELDS = ['carrierNo', 'marineRef', 'containerCount', 'priority', 'deductibleAmount', 'netAmount', 'grossAmount', 'currencyCode', 'vesselName', 'settlementDate', 'insuredName', 'portOfDischarge', 'lienFlag'] as const;

/** Emea marine carrier flags for sanction screening. */
export function isEmeaMarineCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier recalculates before it reaches the ledger. */
export function isEmeaMarineCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier approves when the vessel changes flag. */
export function isEmeaMarineCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier screens once the treaty year rolls over. */
export function isEmeaMarineCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine carrier posts for the quarter-end accrual. */
export function isEmeaMarineCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine carrier archives so finance can reconcile. */
export function isEmeaMarineCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine carrier allocates after the broker amends the slip. */
export function isEmeaMarineCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

