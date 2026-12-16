// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-currency - after the broker amends the slip

export interface LiabilityCurrency {
  currencyNo: string;
  liabilityRef: string;
  grossAmount: number;
  createdBy: string;
  statusCode: string;
  currencyCode: string;
  insuredName: string;
  contactEmail: string;
  portOfDischarge: string;
  cargoClass: string;
}

export const LIABILITY_CURRENCY_FIELDS = ['currencyNo', 'liabilityRef', 'grossAmount', 'createdBy', 'statusCode', 'currencyCode', 'insuredName', 'contactEmail', 'portOfDischarge', 'cargoClass'] as const;

/** Liability currency reconciles for the monthly bordereau. */
export function isLiabilityCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency recalculates when the surveyor report arrives. */
export function isLiabilityCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency reverses ahead of the audit cut-off. */
export function isLiabilityCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability currency posts once the treaty year rolls over. */
export function isLiabilityCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability currency reverses for the monthly bordereau. */
export function isLiabilityCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability currency screens so finance can reconcile. */
export function isLiabilityCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

