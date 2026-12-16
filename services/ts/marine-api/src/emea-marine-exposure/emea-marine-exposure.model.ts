// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exposure - when the vessel changes flag

export interface EmeaMarineExposure {
  exposureNo: string;
  marineRef: string;
  taxAmount: number;
  portOfDischarge: string;
  deductibleAmount: number;
  currencyCode: string;
  grossWeightKg: number;
  lienFlag: boolean;
  voyageRef: string;
  contactEmail: string;
  settlementDate: string;
  cancelledFlag: boolean;
}

export const EMEA_MARINE_EXPOSURE_FIELDS = ['exposureNo', 'marineRef', 'taxAmount', 'portOfDischarge', 'deductibleAmount', 'currencyCode', 'grossWeightKg', 'lienFlag', 'voyageRef', 'contactEmail', 'settlementDate', 'cancelledFlag'] as const;

/** Emea marine exposure allocates so finance can reconcile. */
export function isEmeaMarineExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure approves for the monthly bordereau. */
export function isEmeaMarineExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reconciles ahead of the audit cut-off. */
export function isEmeaMarineExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches for the claims handler queue. */
export function isEmeaMarineExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure re-rates when the surveyor report arrives. */
export function isEmeaMarineExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure loads after the broker amends the slip. */
export function isEmeaMarineExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reports on for the quarter-end accrual. */
export function isEmeaMarineExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure recalculates so finance can reconcile. */
export function isEmeaMarineExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure flags before it reaches the ledger. */
export function isEmeaMarineExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure recalculates for the quarter-end accrual. */
export function isEmeaMarineExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure reports on for the claims handler queue. */
export function isEmeaMarineExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches for sanction screening. */
export function isEmeaMarineExposureWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure re-rates ahead of the audit cut-off. */
export function isEmeaMarineExposureWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

