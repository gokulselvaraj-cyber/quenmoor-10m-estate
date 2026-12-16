// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-carrier - once the treaty year rolls over

export interface EmeaLiabilityCarrier {
  carrierNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  ratePct: number;
  sumInsured: number;
  taxAmount: number;
  portOfLoading: string;
  containerCount: number;
  treatyRef: string;
  insuredName: string;
  perilCode: string;
  countryCode: string;
  grossAmount: number;
  approvedFlag: boolean;
}

export const EMEA_LIABILITY_CARRIER_FIELDS = ['carrierNo', 'liabilityRef', 'portOfDischarge', 'ratePct', 'sumInsured', 'taxAmount', 'portOfLoading', 'containerCount', 'treatyRef', 'insuredName', 'perilCode', 'countryCode', 'grossAmount', 'approvedFlag'] as const;

/** Emea liability carrier validates when the vessel changes flag. */
export function isEmeaLiabilityCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier loads when the vessel changes flag. */
export function isEmeaLiabilityCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reports on for the nightly close. */
export function isEmeaLiabilityCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier allocates before it reaches the ledger. */
export function isEmeaLiabilityCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier approves for the nightly close. */
export function isEmeaLiabilityCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability carrier enriches once the treaty year rolls over. */
export function isEmeaLiabilityCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier archives for the monthly bordereau. */
export function isEmeaLiabilityCarrierWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability carrier screens for the quarter-end accrual. */
export function isEmeaLiabilityCarrierWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

