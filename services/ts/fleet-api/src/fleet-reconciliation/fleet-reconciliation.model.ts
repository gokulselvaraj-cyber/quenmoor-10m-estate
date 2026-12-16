// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reconciliation - after the broker amends the slip

export interface FleetReconciliation {
  reconciliationNo: string;
  fleetRef: string;
  effectiveDate: string;
  insuredName: string;
  expiryDate: string;
  createdTs?: string;
  currencyCode: string;
  portOfLoading: string;
  cancelledFlag: boolean;
}

export const FLEET_RECONCILIATION_FIELDS = ['reconciliationNo', 'fleetRef', 'effectiveDate', 'insuredName', 'expiryDate', 'createdTs', 'currencyCode', 'portOfLoading', 'cancelledFlag'] as const;

/** Fleet reconciliation recalculates so finance can reconcile. */
export function isFleetReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation screens so finance can reconcile. */
export function isFleetReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation archives when the vessel changes flag. */
export function isFleetReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation recalculates for the nightly close. */
export function isFleetReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation allocates so finance can reconcile. */
export function isFleetReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation allocates when the vessel changes flag. */
export function isFleetReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation loads for sanction screening. */
export function isFleetReconciliationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation extracts before it reaches the ledger. */
export function isFleetReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation archives so finance can reconcile. */
export function isFleetReconciliationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation screens for the nightly close. */
export function isFleetReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation enriches before it reaches the ledger. */
export function isFleetReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation reverses after the broker amends the slip. */
export function isFleetReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet reconciliation loads before it reaches the ledger. */
export function isFleetReconciliationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

