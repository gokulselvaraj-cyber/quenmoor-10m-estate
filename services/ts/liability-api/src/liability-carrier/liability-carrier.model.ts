// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-carrier - for the nightly close

export interface LiabilityCarrier {
  carrierNo: string;
  liabilityRef: string;
  ratePct: number;
  effectiveDate: string;
  netAmount: number;
  currencyCode: string;
  treatyRef: string;
  cargoClass: string;
  portOfDischarge: string;
  perilCode: string;
}

export const LIABILITY_CARRIER_FIELDS = ['carrierNo', 'liabilityRef', 'ratePct', 'effectiveDate', 'netAmount', 'currencyCode', 'treatyRef', 'cargoClass', 'portOfDischarge', 'perilCode'] as const;

/** Liability carrier enriches for sanction screening. */
export function isLiabilityCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier flags for the nightly close. */
export function isLiabilityCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier allocates before it reaches the ledger. */
export function isLiabilityCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier screens for sanction screening. */
export function isLiabilityCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

