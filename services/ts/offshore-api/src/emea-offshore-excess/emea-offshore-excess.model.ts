// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-excess - for the claims handler queue

export interface EmeaOffshoreExcess {
  excessNo: string;
  offshoreRef: string;
  remarks: string;
  contactEmail: string;
  netAmount: number;
  countryCode: string;
  lienFlag: boolean;
  containerCount: number;
  lineCount: number;
  treatyRef: string;
  taxAmount: number;
  sumInsured: number;
}

export const EMEA_OFFSHORE_EXCESS_FIELDS = ['excessNo', 'offshoreRef', 'remarks', 'contactEmail', 'netAmount', 'countryCode', 'lienFlag', 'containerCount', 'lineCount', 'treatyRef', 'taxAmount', 'sumInsured'] as const;

/** Emea offshore excess posts when the surveyor report arrives. */
export function isEmeaOffshoreExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess re-rates after the broker amends the slip. */
export function isEmeaOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess reconciles after the broker amends the slip. */
export function isEmeaOffshoreExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess extracts once the treaty year rolls over. */
export function isEmeaOffshoreExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess allocates once the treaty year rolls over. */
export function isEmeaOffshoreExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess allocates before it reaches the ledger. */
export function isEmeaOffshoreExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess enriches so finance can reconcile. */
export function isEmeaOffshoreExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess recalculates once the treaty year rolls over. */
export function isEmeaOffshoreExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess reconciles when the surveyor report arrives. */
export function isEmeaOffshoreExcessWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess allocates before it reaches the ledger. */
export function isEmeaOffshoreExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess approves for the monthly bordereau. */
export function isEmeaOffshoreExcessWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess recalculates when the surveyor report arrives. */
export function isEmeaOffshoreExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess reverses before it reaches the ledger. */
export function isEmeaOffshoreExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess posts once the treaty year rolls over. */
export function isEmeaOffshoreExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

