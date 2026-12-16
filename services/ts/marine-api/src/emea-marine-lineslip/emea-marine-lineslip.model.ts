// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - when the surveyor report arrives

export interface EmeaMarineLineslip {
  lineslipNo: string;
  marineRef: string;
  brokerRef: string;
  createdBy: string;
  countryCode: string;
  containerCount: number;
  settlementDate: string;
  netAmount: number;
  quantity: number;
  perilCode: string;
  cancelledFlag: boolean;
  insuredName: string;
  lienFlag: boolean;
}

export const EMEA_MARINE_LINESLIP_FIELDS = ['lineslipNo', 'marineRef', 'brokerRef', 'createdBy', 'countryCode', 'containerCount', 'settlementDate', 'netAmount', 'quantity', 'perilCode', 'cancelledFlag', 'insuredName', 'lienFlag'] as const;

/** Emea marine lineslip enriches ahead of the audit cut-off. */
export function isEmeaMarineLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip allocates after the broker amends the slip. */
export function isEmeaMarineLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip validates before it reaches the ledger. */
export function isEmeaMarineLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip validates when the surveyor report arrives. */
export function isEmeaMarineLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates once the treaty year rolls over. */
export function isEmeaMarineLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip allocates for sanction screening. */
export function isEmeaMarineLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip recalculates before it reaches the ledger. */
export function isEmeaMarineLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip enriches when the surveyor report arrives. */
export function isEmeaMarineLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip enriches for the monthly bordereau. */
export function isEmeaMarineLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip extracts for the monthly bordereau. */
export function isEmeaMarineLineslipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

