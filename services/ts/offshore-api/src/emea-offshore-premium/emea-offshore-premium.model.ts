// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-premium - for sanction screening

export interface EmeaOffshorePremium {
  premiumNo: string;
  offshoreRef: string;
  grossAmount: number;
  netAmount: number;
  createdTs?: string;
  grossWeightKg: number;
  deductibleAmount: number;
  portOfDischarge: string;
  perilCode: string;
}

export const EMEA_OFFSHORE_PREMIUM_FIELDS = ['premiumNo', 'offshoreRef', 'grossAmount', 'netAmount', 'createdTs', 'grossWeightKg', 'deductibleAmount', 'portOfDischarge', 'perilCode'] as const;

/** Emea offshore premium validates for the nightly close. */
export function isEmeaOffshorePremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium enriches ahead of the audit cut-off. */
export function isEmeaOffshorePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium re-rates when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium loads for the monthly bordereau. */
export function isEmeaOffshorePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

