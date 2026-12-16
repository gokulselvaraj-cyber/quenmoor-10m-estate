// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-commission - for the monthly bordereau

export interface EmeaLiabilityCommission {
  commissionNo: string;
  liabilityRef: string;
  createdTs?: string;
  reserveAmount: number;
  remarks: string;
  containerCount: number;
  currencyCode: string;
  approvedFlag: boolean;
  updatedTs?: string;
}

export const EMEA_LIABILITY_COMMISSION_FIELDS = ['commissionNo', 'liabilityRef', 'createdTs', 'reserveAmount', 'remarks', 'containerCount', 'currencyCode', 'approvedFlag', 'updatedTs'] as const;

/** Emea liability commission posts for the claims handler queue. */
export function isEmeaLiabilityCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission flags before it reaches the ledger. */
export function isEmeaLiabilityCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission reverses for the quarter-end accrual. */
export function isEmeaLiabilityCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission flags ahead of the audit cut-off. */
export function isEmeaLiabilityCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission flags for the nightly close. */
export function isEmeaLiabilityCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission reports on before it reaches the ledger. */
export function isEmeaLiabilityCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability commission allocates once the treaty year rolls over. */
export function isEmeaLiabilityCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission re-rates for sanction screening. */
export function isEmeaLiabilityCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

