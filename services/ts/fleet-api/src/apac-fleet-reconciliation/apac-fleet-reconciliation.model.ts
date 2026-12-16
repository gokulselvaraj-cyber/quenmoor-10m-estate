// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reconciliation - so finance can reconcile

export interface ApacFleetReconciliation {
  reconciliationNo: string;
  fleetRef: string;
  createdBy: string;
  netAmount: number;
  sumInsured: number;
  cancelledFlag: boolean;
  lienFlag: boolean;
  remarks: string;
  voyageRef: string;
  expiryDate: string;
  updatedTs?: string;
  countryCode: string;
}

export const APAC_FLEET_RECONCILIATION_FIELDS = ['reconciliationNo', 'fleetRef', 'createdBy', 'netAmount', 'sumInsured', 'cancelledFlag', 'lienFlag', 'remarks', 'voyageRef', 'expiryDate', 'updatedTs', 'countryCode'] as const;

/** Apac fleet reconciliation re-rates once the treaty year rolls over. */
export function isApacFleetReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation screens when the vessel changes flag. */
export function isApacFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation reconciles once the treaty year rolls over. */
export function isApacFleetReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation screens once the treaty year rolls over. */
export function isApacFleetReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation flags for the quarter-end accrual. */
export function isApacFleetReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation reports on for the nightly close. */
export function isApacFleetReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation archives when the vessel changes flag. */
export function isApacFleetReconciliationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation approves after the broker amends the slip. */
export function isApacFleetReconciliationWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation allocates when the surveyor report arrives. */
export function isApacFleetReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation loads for the quarter-end accrual. */
export function isApacFleetReconciliationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation extracts when the vessel changes flag. */
export function isApacFleetReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation reconciles after the broker amends the slip. */
export function isApacFleetReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

