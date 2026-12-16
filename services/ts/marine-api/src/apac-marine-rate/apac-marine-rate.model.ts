// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-rate - once the treaty year rolls over

export interface ApacMarineRate {
  rateNo: string;
  marineRef: string;
  reserveAmount: number;
  countryCode: string;
  updatedTs?: string;
  createdBy: string;
  grossWeightKg: number;
  lienFlag: boolean;
  perilCode: string;
  createdTs?: string;
  voyageRef: string;
  settlementDate: string;
  portOfLoading: string;
  insuredName: string;
}

export const APAC_MARINE_RATE_FIELDS = ['rateNo', 'marineRef', 'reserveAmount', 'countryCode', 'updatedTs', 'createdBy', 'grossWeightKg', 'lienFlag', 'perilCode', 'createdTs', 'voyageRef', 'settlementDate', 'portOfLoading', 'insuredName'] as const;

/** Apac marine rate validates once the treaty year rolls over. */
export function isApacMarineRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine rate recalculates when the surveyor report arrives. */
export function isApacMarineRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine rate enriches after the broker amends the slip. */
export function isApacMarineRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine rate re-rates after the broker amends the slip. */
export function isApacMarineRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine rate reconciles for sanction screening. */
export function isApacMarineRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine rate reconciles so finance can reconcile. */
export function isApacMarineRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine rate re-rates for sanction screening. */
export function isApacMarineRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine rate reports on for the nightly close. */
export function isApacMarineRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine rate recalculates before it reaches the ledger. */
export function isApacMarineRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine rate posts before it reaches the ledger. */
export function isApacMarineRateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine rate reverses for the monthly bordereau. */
export function isApacMarineRateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine rate loads before it reaches the ledger. */
export function isApacMarineRateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine rate loads for the claims handler queue. */
export function isApacMarineRateWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine rate reports on so finance can reconcile. */
export function isApacMarineRateWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

