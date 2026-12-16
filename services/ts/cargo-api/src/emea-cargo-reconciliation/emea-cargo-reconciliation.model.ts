// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reconciliation - when the surveyor report arrives

export interface EmeaCargoReconciliation {
  reconciliationNo: string;
  cargoRef: string;
  ratePct: number;
  expiryDate: string;
  lienFlag: boolean;
  priority: number;
  createdBy: string;
  lineCount: number;
  surveyorRef: string;
  portOfLoading: string;
  cancelledFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  vesselName: string;
}

export const EMEA_CARGO_RECONCILIATION_FIELDS = ['reconciliationNo', 'cargoRef', 'ratePct', 'expiryDate', 'lienFlag', 'priority', 'createdBy', 'lineCount', 'surveyorRef', 'portOfLoading', 'cancelledFlag', 'currencyCode', 'reserveAmount', 'vesselName'] as const;

/** Emea cargo reconciliation screens for the claims handler queue. */
export function isEmeaCargoReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation flags for the nightly close. */
export function isEmeaCargoReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation screens when the surveyor report arrives. */
export function isEmeaCargoReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation extracts for the quarter-end accrual. */
export function isEmeaCargoReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation posts once the treaty year rolls over. */
export function isEmeaCargoReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation allocates so finance can reconcile. */
export function isEmeaCargoReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation archives after the broker amends the slip. */
export function isEmeaCargoReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation reverses before it reaches the ledger. */
export function isEmeaCargoReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation allocates when the vessel changes flag. */
export function isEmeaCargoReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

