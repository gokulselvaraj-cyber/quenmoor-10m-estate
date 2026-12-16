// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exposure - before it reaches the ledger

export interface EmeaOffshoreExposure {
  exposureNo: string;
  offshoreRef: string;
  grossAmount: number;
  settlementDate: string;
  reserveAmount: number;
  portOfDischarge: string;
  deductibleAmount: number;
  sumInsured: number;
  currencyCode: string;
}

export const EMEA_OFFSHORE_EXPOSURE_FIELDS = ['exposureNo', 'offshoreRef', 'grossAmount', 'settlementDate', 'reserveAmount', 'portOfDischarge', 'deductibleAmount', 'sumInsured', 'currencyCode'] as const;

/** Emea offshore exposure reconciles for the quarter-end accrual. */
export function isEmeaOffshoreExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reverses once the treaty year rolls over. */
export function isEmeaOffshoreExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure loads so finance can reconcile. */
export function isEmeaOffshoreExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure allocates before it reaches the ledger. */
export function isEmeaOffshoreExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reports on once the treaty year rolls over. */
export function isEmeaOffshoreExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure posts when the vessel changes flag. */
export function isEmeaOffshoreExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure extracts when the vessel changes flag. */
export function isEmeaOffshoreExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure posts before it reaches the ledger. */
export function isEmeaOffshoreExposureWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure re-rates when the surveyor report arrives. */
export function isEmeaOffshoreExposureWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure re-rates after the broker amends the slip. */
export function isEmeaOffshoreExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure validates after the broker amends the slip. */
export function isEmeaOffshoreExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure approves for sanction screening. */
export function isEmeaOffshoreExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reconciles for the claims handler queue. */
export function isEmeaOffshoreExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure loads for the quarter-end accrual. */
export function isEmeaOffshoreExposureWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

