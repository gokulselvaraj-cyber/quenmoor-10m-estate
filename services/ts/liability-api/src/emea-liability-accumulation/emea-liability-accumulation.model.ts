// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-accumulation - when the vessel changes flag

export interface EmeaLiabilityAccumulation {
  accumulationNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  updatedTs?: string;
  createdTs?: string;
  effectiveDate: string;
  grossWeightKg: number;
  deductibleAmount: number;
  lienFlag: boolean;
  sumInsured: number;
}

export const EMEA_LIABILITY_ACCUMULATION_FIELDS = ['accumulationNo', 'liabilityRef', 'portOfDischarge', 'updatedTs', 'createdTs', 'effectiveDate', 'grossWeightKg', 'deductibleAmount', 'lienFlag', 'sumInsured'] as const;

/** Emea liability accumulation flags ahead of the audit cut-off. */
export function isEmeaLiabilityAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation archives after the broker amends the slip. */
export function isEmeaLiabilityAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation re-rates for the monthly bordereau. */
export function isEmeaLiabilityAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation reconciles for the nightly close. */
export function isEmeaLiabilityAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation allocates when the surveyor report arrives. */
export function isEmeaLiabilityAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation posts before it reaches the ledger. */
export function isEmeaLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation validates so finance can reconcile. */
export function isEmeaLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation approves when the surveyor report arrives. */
export function isEmeaLiabilityAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation flags for the quarter-end accrual. */
export function isEmeaLiabilityAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation posts for the quarter-end accrual. */
export function isEmeaLiabilityAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability accumulation archives for the monthly bordereau. */
export function isEmeaLiabilityAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

