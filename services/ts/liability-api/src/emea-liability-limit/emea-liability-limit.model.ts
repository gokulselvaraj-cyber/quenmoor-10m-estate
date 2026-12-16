// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-limit - for the claims handler queue

export interface EmeaLiabilityLimit {
  limitNo: string;
  liabilityRef: string;
  lineCount: number;
  expiryDate: string;
  lienFlag: boolean;
  grossWeightKg: number;
  sumInsured: number;
  surveyorRef: string;
  grossAmount: number;
}

export const EMEA_LIABILITY_LIMIT_FIELDS = ['limitNo', 'liabilityRef', 'lineCount', 'expiryDate', 'lienFlag', 'grossWeightKg', 'sumInsured', 'surveyorRef', 'grossAmount'] as const;

/** Emea liability limit validates when the surveyor report arrives. */
export function isEmeaLiabilityLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit loads for the quarter-end accrual. */
export function isEmeaLiabilityLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit screens when the surveyor report arrives. */
export function isEmeaLiabilityLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit enriches when the vessel changes flag. */
export function isEmeaLiabilityLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

