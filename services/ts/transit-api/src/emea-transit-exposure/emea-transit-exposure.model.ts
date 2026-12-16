// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exposure - when the vessel changes flag

export interface EmeaTransitExposure {
  exposureNo: string;
  transitRef: string;
  lienFlag: boolean;
  createdBy: string;
  grossWeightKg: number;
  reserveAmount: number;
  treatyRef: string;
  insuredName: string;
  createdTs?: string;
  settlementDate: string;
  remarks: string;
  priority: number;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const EMEA_TRANSIT_EXPOSURE_FIELDS = ['exposureNo', 'transitRef', 'lienFlag', 'createdBy', 'grossWeightKg', 'reserveAmount', 'treatyRef', 'insuredName', 'createdTs', 'settlementDate', 'remarks', 'priority', 'deductibleAmount', 'approvedFlag'] as const;

/** Emea transit exposure reverses once the treaty year rolls over. */
export function isEmeaTransitExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reports on for the quarter-end accrual. */
export function isEmeaTransitExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure loads when the vessel changes flag. */
export function isEmeaTransitExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure archives before it reaches the ledger. */
export function isEmeaTransitExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure enriches once the treaty year rolls over. */
export function isEmeaTransitExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reports on ahead of the audit cut-off. */
export function isEmeaTransitExposureWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure enriches before it reaches the ledger. */
export function isEmeaTransitExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reports on for the nightly close. */
export function isEmeaTransitExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure recalculates before it reaches the ledger. */
export function isEmeaTransitExposureWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure recalculates when the surveyor report arrives. */
export function isEmeaTransitExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure posts for the monthly bordereau. */
export function isEmeaTransitExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

