// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exclusion - for the nightly close

export interface EmeaMarineExclusion {
  exclusionNo: string;
  marineRef: string;
  remarks: string;
  surveyorRef: string;
  currencyCode: string;
  reserveAmount: number;
  createdTs?: string;
  contactEmail: string;
  treatyRef: string;
  grossAmount: number;
  cargoClass: string;
  brokerRef: string;
  lienFlag: boolean;
  settlementDate: string;
}

export const EMEA_MARINE_EXCLUSION_FIELDS = ['exclusionNo', 'marineRef', 'remarks', 'surveyorRef', 'currencyCode', 'reserveAmount', 'createdTs', 'contactEmail', 'treatyRef', 'grossAmount', 'cargoClass', 'brokerRef', 'lienFlag', 'settlementDate'] as const;

/** Emea marine exclusion posts when the surveyor report arrives. */
export function isEmeaMarineExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion extracts for the quarter-end accrual. */
export function isEmeaMarineExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion loads so finance can reconcile. */
export function isEmeaMarineExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion reports on for sanction screening. */
export function isEmeaMarineExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion recalculates for the quarter-end accrual. */
export function isEmeaMarineExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion recalculates after the broker amends the slip. */
export function isEmeaMarineExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion loads when the surveyor report arrives. */
export function isEmeaMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion posts so finance can reconcile. */
export function isEmeaMarineExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion screens once the treaty year rolls over. */
export function isEmeaMarineExclusionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion validates when the surveyor report arrives. */
export function isEmeaMarineExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

