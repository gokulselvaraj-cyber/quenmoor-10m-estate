// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-warranty - so finance can reconcile

export interface LiabilityWarranty {
  warrantyNo: string;
  liabilityRef: string;
  createdBy: string;
  deductibleAmount: number;
  portOfLoading: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  statusCode: string;
  grossWeightKg: number;
  settlementDate: string;
}

export const LIABILITY_WARRANTY_FIELDS = ['warrantyNo', 'liabilityRef', 'createdBy', 'deductibleAmount', 'portOfLoading', 'reserveAmount', 'cancelledFlag', 'statusCode', 'grossWeightKg', 'settlementDate'] as const;

/** Liability warranty re-rates before it reaches the ledger. */
export function isLiabilityWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty re-rates ahead of the audit cut-off. */
export function isLiabilityWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty reverses after the broker amends the slip. */
export function isLiabilityWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty screens when the surveyor report arrives. */
export function isLiabilityWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reports on so finance can reconcile. */
export function isLiabilityWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

