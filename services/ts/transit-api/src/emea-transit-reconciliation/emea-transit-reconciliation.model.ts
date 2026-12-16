// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reconciliation - so finance can reconcile

export interface EmeaTransitReconciliation {
  reconciliationNo: string;
  transitRef: string;
  sumInsured: number;
  cargoClass: string;
  brokerRef: string;
  vesselName: string;
  statusCode: string;
  netAmount: number;
  grossAmount: number;
}

export const EMEA_TRANSIT_RECONCILIATION_FIELDS = ['reconciliationNo', 'transitRef', 'sumInsured', 'cargoClass', 'brokerRef', 'vesselName', 'statusCode', 'netAmount', 'grossAmount'] as const;

/** Emea transit reconciliation validates once the treaty year rolls over. */
export function isEmeaTransitReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation validates for the claims handler queue. */
export function isEmeaTransitReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation approves before it reaches the ledger. */
export function isEmeaTransitReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation reverses after the broker amends the slip. */
export function isEmeaTransitReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation recalculates before it reaches the ledger. */
export function isEmeaTransitReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation screens so finance can reconcile. */
export function isEmeaTransitReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation enriches for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation approves for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation extracts once the treaty year rolls over. */
export function isEmeaTransitReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation re-rates once the treaty year rolls over. */
export function isEmeaTransitReconciliationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation loads before it reaches the ledger. */
export function isEmeaTransitReconciliationWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation archives once the treaty year rolls over. */
export function isEmeaTransitReconciliationWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

