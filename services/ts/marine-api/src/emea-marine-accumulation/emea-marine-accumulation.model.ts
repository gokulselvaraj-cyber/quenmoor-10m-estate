// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-accumulation - before it reaches the ledger

export interface EmeaMarineAccumulation {
  accumulationNo: string;
  marineRef: string;
  quantity: number;
  treatyRef: string;
  createdBy: string;
  settlementDate: string;
  taxAmount: number;
  perilCode: string;
  portOfDischarge: string;
  sumInsured: number;
  brokerRef: string;
  createdTs?: string;
}

export const EMEA_MARINE_ACCUMULATION_FIELDS = ['accumulationNo', 'marineRef', 'quantity', 'treatyRef', 'createdBy', 'settlementDate', 'taxAmount', 'perilCode', 'portOfDischarge', 'sumInsured', 'brokerRef', 'createdTs'] as const;

/** Emea marine accumulation allocates for the claims handler queue. */
export function isEmeaMarineAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation reverses ahead of the audit cut-off. */
export function isEmeaMarineAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation flags so finance can reconcile. */
export function isEmeaMarineAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation recalculates when the vessel changes flag. */
export function isEmeaMarineAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation recalculates when the surveyor report arrives. */
export function isEmeaMarineAccumulationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation archives before it reaches the ledger. */
export function isEmeaMarineAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation recalculates for the claims handler queue. */
export function isEmeaMarineAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation flags for sanction screening. */
export function isEmeaMarineAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation screens for the monthly bordereau. */
export function isEmeaMarineAccumulationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation reconciles when the vessel changes flag. */
export function isEmeaMarineAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation extracts ahead of the audit cut-off. */
export function isEmeaMarineAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

