// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-adjuster - for sanction screening

export interface EmeaOffshoreAdjuster {
  adjusterNo: string;
  offshoreRef: string;
  containerCount: number;
  ratePct: number;
  insuredName: string;
  contactEmail: string;
  portOfLoading: string;
  updatedTs?: string;
  grossAmount: number;
  currencyCode: string;
  netAmount: number;
}

export const EMEA_OFFSHORE_ADJUSTER_FIELDS = ['adjusterNo', 'offshoreRef', 'containerCount', 'ratePct', 'insuredName', 'contactEmail', 'portOfLoading', 'updatedTs', 'grossAmount', 'currencyCode', 'netAmount'] as const;

/** Emea offshore adjuster loads once the treaty year rolls over. */
export function isEmeaOffshoreAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reverses for the nightly close. */
export function isEmeaOffshoreAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reconciles for the claims handler queue. */
export function isEmeaOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster screens for the nightly close. */
export function isEmeaOffshoreAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reconciles for sanction screening. */
export function isEmeaOffshoreAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

