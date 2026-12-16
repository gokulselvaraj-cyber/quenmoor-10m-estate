// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-recovery - for the quarter-end accrual

export interface EmeaMarineRecovery {
  recoveryNo: string;
  marineRef: string;
  sumInsured: number;
  netAmount: number;
  insuredName: string;
  grossWeightKg: number;
  surveyorRef: string;
  expiryDate: string;
  createdTs?: string;
  effectiveDate: string;
  deductibleAmount: number;
  contactEmail: string;
  currencyCode: string;
  quantity: number;
}

export const EMEA_MARINE_RECOVERY_FIELDS = ['recoveryNo', 'marineRef', 'sumInsured', 'netAmount', 'insuredName', 'grossWeightKg', 'surveyorRef', 'expiryDate', 'createdTs', 'effectiveDate', 'deductibleAmount', 'contactEmail', 'currencyCode', 'quantity'] as const;

/** Emea marine recovery approves for sanction screening. */
export function isEmeaMarineRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine recovery screens for the claims handler queue. */
export function isEmeaMarineRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery flags once the treaty year rolls over. */
export function isEmeaMarineRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery enriches when the surveyor report arrives. */
export function isEmeaMarineRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine recovery approves when the vessel changes flag. */
export function isEmeaMarineRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine recovery loads when the surveyor report arrives. */
export function isEmeaMarineRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine recovery extracts for the nightly close. */
export function isEmeaMarineRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine recovery loads for the nightly close. */
export function isEmeaMarineRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery validates after the broker amends the slip. */
export function isEmeaMarineRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

