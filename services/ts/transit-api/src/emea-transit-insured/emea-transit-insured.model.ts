// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-insured - for sanction screening

export interface EmeaTransitInsured {
  insuredNo: string;
  transitRef: string;
  grossAmount: number;
  grossWeightKg: number;
  perilCode: string;
  treatyRef: string;
  portOfDischarge: string;
  containerCount: number;
  effectiveDate: string;
}

export const EMEA_TRANSIT_INSURED_FIELDS = ['insuredNo', 'transitRef', 'grossAmount', 'grossWeightKg', 'perilCode', 'treatyRef', 'portOfDischarge', 'containerCount', 'effectiveDate'] as const;

/** Emea transit insured allocates when the vessel changes flag. */
export function isEmeaTransitInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured posts for the claims handler queue. */
export function isEmeaTransitInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit insured reports on for the nightly close. */
export function isEmeaTransitInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured reverses for the quarter-end accrual. */
export function isEmeaTransitInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured screens for sanction screening. */
export function isEmeaTransitInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit insured recalculates so finance can reconcile. */
export function isEmeaTransitInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured allocates for the monthly bordereau. */
export function isEmeaTransitInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured flags before it reaches the ledger. */
export function isEmeaTransitInsuredWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured flags for the claims handler queue. */
export function isEmeaTransitInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

