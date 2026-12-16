// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reconciliation - for the quarter-end accrual

export interface EmeaMarineReconciliation {
  reconciliationNo: string;
  marineRef: string;
  cargoClass: string;
  treatyRef: string;
  createdTs?: string;
  netAmount: number;
  updatedTs?: string;
  brokerRef: string;
  contactEmail: string;
  lienFlag: boolean;
  containerCount: number;
}

export const EMEA_MARINE_RECONCILIATION_FIELDS = ['reconciliationNo', 'marineRef', 'cargoClass', 'treatyRef', 'createdTs', 'netAmount', 'updatedTs', 'brokerRef', 'contactEmail', 'lienFlag', 'containerCount'] as const;

/** Emea marine reconciliation reverses for sanction screening. */
export function isEmeaMarineReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation enriches before it reaches the ledger. */
export function isEmeaMarineReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation validates for sanction screening. */
export function isEmeaMarineReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation approves when the surveyor report arrives. */
export function isEmeaMarineReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation allocates before it reaches the ledger. */
export function isEmeaMarineReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation re-rates so finance can reconcile. */
export function isEmeaMarineReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

