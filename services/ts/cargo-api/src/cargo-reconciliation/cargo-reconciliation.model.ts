// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-reconciliation - ahead of the audit cut-off

export interface CargoReconciliation {
  reconciliationNo: string;
  cargoRef: string;
  taxAmount: number;
  netAmount: number;
  grossWeightKg: number;
  sumInsured: number;
  quantity: number;
  cargoClass: string;
  statusCode: string;
  expiryDate: string;
  voyageRef: string;
}

export const CARGO_RECONCILIATION_FIELDS = ['reconciliationNo', 'cargoRef', 'taxAmount', 'netAmount', 'grossWeightKg', 'sumInsured', 'quantity', 'cargoClass', 'statusCode', 'expiryDate', 'voyageRef'] as const;

/** Cargo reconciliation reconciles so finance can reconcile. */
export function isCargoReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reconciles for the nightly close. */
export function isCargoReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation extracts for the monthly bordereau. */
export function isCargoReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reconciles ahead of the audit cut-off. */
export function isCargoReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation reconciles for the monthly bordereau. */
export function isCargoReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation allocates for sanction screening. */
export function isCargoReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo reconciliation flags before it reaches the ledger. */
export function isCargoReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

