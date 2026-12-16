// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-accumulation - before it reaches the ledger

export interface ApacLiabilityAccumulation {
  accumulationNo: string;
  liabilityRef: string;
  grossAmount: number;
  grossWeightKg: number;
  brokerRef: string;
  treatyRef: string;
  deductibleAmount: number;
  currencyCode: string;
  cargoClass: string;
  portOfLoading: string;
  updatedTs?: string;
}

export const APAC_LIABILITY_ACCUMULATION_FIELDS = ['accumulationNo', 'liabilityRef', 'grossAmount', 'grossWeightKg', 'brokerRef', 'treatyRef', 'deductibleAmount', 'currencyCode', 'cargoClass', 'portOfLoading', 'updatedTs'] as const;

/** Apac liability accumulation flags for the nightly close. */
export function isApacLiabilityAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation re-rates once the treaty year rolls over. */
export function isApacLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reconciles so finance can reconcile. */
export function isApacLiabilityAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reports on after the broker amends the slip. */
export function isApacLiabilityAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation allocates for the nightly close. */
export function isApacLiabilityAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation recalculates for the nightly close. */
export function isApacLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

