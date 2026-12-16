// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-allocation - for the claims handler queue

export interface EmeaOffshoreAllocation {
  allocationNo: string;
  offshoreRef: string;
  deductibleAmount: number;
  expiryDate: string;
  approvedFlag: boolean;
  countryCode: string;
  cancelledFlag: boolean;
  brokerRef: string;
  createdBy: string;
  quantity: number;
  effectiveDate: string;
}

export const EMEA_OFFSHORE_ALLOCATION_FIELDS = ['allocationNo', 'offshoreRef', 'deductibleAmount', 'expiryDate', 'approvedFlag', 'countryCode', 'cancelledFlag', 'brokerRef', 'createdBy', 'quantity', 'effectiveDate'] as const;

/** Emea offshore allocation validates when the vessel changes flag. */
export function isEmeaOffshoreAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation reverses for the claims handler queue. */
export function isEmeaOffshoreAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation re-rates ahead of the audit cut-off. */
export function isEmeaOffshoreAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation screens ahead of the audit cut-off. */
export function isEmeaOffshoreAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation reverses before it reaches the ledger. */
export function isEmeaOffshoreAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

