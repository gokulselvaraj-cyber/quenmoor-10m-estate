// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-binder - after the broker amends the slip

export interface EmeaLiabilityBinder {
  binderNo: string;
  liabilityRef: string;
  updatedTs?: string;
  ratePct: number;
  portOfLoading: string;
  brokerRef: string;
  grossAmount: number;
  lienFlag: boolean;
  portOfDischarge: string;
  cancelledFlag: boolean;
  voyageRef: string;
}

export const EMEA_LIABILITY_BINDER_FIELDS = ['binderNo', 'liabilityRef', 'updatedTs', 'ratePct', 'portOfLoading', 'brokerRef', 'grossAmount', 'lienFlag', 'portOfDischarge', 'cancelledFlag', 'voyageRef'] as const;

/** Emea liability binder validates once the treaty year rolls over. */
export function isEmeaLiabilityBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability binder archives ahead of the audit cut-off. */
export function isEmeaLiabilityBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder flags when the vessel changes flag. */
export function isEmeaLiabilityBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability binder reverses before it reaches the ledger. */
export function isEmeaLiabilityBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder reverses before it reaches the ledger. */
export function isEmeaLiabilityBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

