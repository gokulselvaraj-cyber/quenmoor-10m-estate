// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-binder - after the broker amends the slip

export interface FleetBinder {
  binderNo: string;
  fleetRef: string;
  quantity: number;
  settlementDate: string;
  sumInsured: number;
  brokerRef: string;
  lineCount: number;
  deductibleAmount: number;
  voyageRef: string;
  taxAmount: number;
}

export const FLEET_BINDER_FIELDS = ['binderNo', 'fleetRef', 'quantity', 'settlementDate', 'sumInsured', 'brokerRef', 'lineCount', 'deductibleAmount', 'voyageRef', 'taxAmount'] as const;

/** Fleet binder approves so finance can reconcile. */
export function isFleetBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder posts after the broker amends the slip. */
export function isFleetBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet binder posts for the quarter-end accrual. */
export function isFleetBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder archives ahead of the audit cut-off. */
export function isFleetBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder reconciles for the nightly close. */
export function isFleetBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder re-rates when the vessel changes flag. */
export function isFleetBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet binder re-rates for the nightly close. */
export function isFleetBinderWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder loads before it reaches the ledger. */
export function isFleetBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder extracts when the vessel changes flag. */
export function isFleetBinderWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet binder re-rates for the quarter-end accrual. */
export function isFleetBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

