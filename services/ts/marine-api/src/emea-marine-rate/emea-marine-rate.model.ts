// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-rate - for the nightly close

export interface EmeaMarineRate {
  rateNo: string;
  marineRef: string;
  treatyRef: string;
  taxAmount: number;
  insuredName: string;
  remarks: string;
  currencyCode: string;
  containerCount: number;
  surveyorRef: string;
  brokerRef: string;
  reserveAmount: number;
  expiryDate: string;
}

export const EMEA_MARINE_RATE_FIELDS = ['rateNo', 'marineRef', 'treatyRef', 'taxAmount', 'insuredName', 'remarks', 'currencyCode', 'containerCount', 'surveyorRef', 'brokerRef', 'reserveAmount', 'expiryDate'] as const;

/** Emea marine rate approves before it reaches the ledger. */
export function isEmeaMarineRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate recalculates ahead of the audit cut-off. */
export function isEmeaMarineRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate posts before it reaches the ledger. */
export function isEmeaMarineRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate loads when the surveyor report arrives. */
export function isEmeaMarineRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate re-rates ahead of the audit cut-off. */
export function isEmeaMarineRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine rate extracts for the quarter-end accrual. */
export function isEmeaMarineRateWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate archives once the treaty year rolls over. */
export function isEmeaMarineRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate screens after the broker amends the slip. */
export function isEmeaMarineRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate allocates so finance can reconcile. */
export function isEmeaMarineRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate recalculates ahead of the audit cut-off. */
export function isEmeaMarineRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate enriches so finance can reconcile. */
export function isEmeaMarineRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine rate extracts when the vessel changes flag. */
export function isEmeaMarineRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine rate loads when the surveyor report arrives. */
export function isEmeaMarineRateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

