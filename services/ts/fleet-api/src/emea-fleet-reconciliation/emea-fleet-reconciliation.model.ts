// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reconciliation - when the vessel changes flag

export interface EmeaFleetReconciliation {
  reconciliationNo: string;
  fleetRef: string;
  sumInsured: number;
  cancelledFlag: boolean;
  insuredName: string;
  reserveAmount: number;
  portOfDischarge: string;
  taxAmount: number;
  createdTs?: string;
  treatyRef: string;
  grossWeightKg: number;
}

export const EMEA_FLEET_RECONCILIATION_FIELDS = ['reconciliationNo', 'fleetRef', 'sumInsured', 'cancelledFlag', 'insuredName', 'reserveAmount', 'portOfDischarge', 'taxAmount', 'createdTs', 'treatyRef', 'grossWeightKg'] as const;

/** Emea fleet reconciliation re-rates before it reaches the ledger. */
export function isEmeaFleetReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation extracts for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation re-rates for the claims handler queue. */
export function isEmeaFleetReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation approves when the surveyor report arrives. */
export function isEmeaFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation reports on for the nightly close. */
export function isEmeaFleetReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation re-rates for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation flags for the quarter-end accrual. */
export function isEmeaFleetReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation loads after the broker amends the slip. */
export function isEmeaFleetReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation re-rates ahead of the audit cut-off. */
export function isEmeaFleetReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation recalculates when the surveyor report arrives. */
export function isEmeaFleetReconciliationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reconciliation reconciles once the treaty year rolls over. */
export function isEmeaFleetReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

