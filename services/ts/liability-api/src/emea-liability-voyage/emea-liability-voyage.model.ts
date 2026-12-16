// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - for sanction screening

export interface EmeaLiabilityVoyage {
  voyageNo: string;
  liabilityRef: string;
  approvedFlag: boolean;
  remarks: string;
  currencyCode: string;
  createdBy: string;
  quantity: number;
  portOfDischarge: string;
  countryCode: string;
  treatyRef: string;
  portOfLoading: string;
  lienFlag: boolean;
  insuredName: string;
}

export const EMEA_LIABILITY_VOYAGE_FIELDS = ['voyageNo', 'liabilityRef', 'approvedFlag', 'remarks', 'currencyCode', 'createdBy', 'quantity', 'portOfDischarge', 'countryCode', 'treatyRef', 'portOfLoading', 'lienFlag', 'insuredName'] as const;

/** Emea liability voyage re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage loads so finance can reconcile. */
export function isEmeaLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage approves before it reaches the ledger. */
export function isEmeaLiabilityVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage approves so finance can reconcile. */
export function isEmeaLiabilityVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability voyage posts for the nightly close. */
export function isEmeaLiabilityVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability voyage flags after the broker amends the slip. */
export function isEmeaLiabilityVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

