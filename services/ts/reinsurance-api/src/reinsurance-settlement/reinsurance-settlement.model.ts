// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-settlement - for the nightly close

export interface ReinsuranceSettlement {
  settlementNo: string;
  reinsuranceRef: string;
  contactEmail: string;
  brokerRef: string;
  taxAmount: number;
  vesselName: string;
  grossWeightKg: number;
  quantity: number;
  deductibleAmount: number;
}

export const REINSURANCE_SETTLEMENT_FIELDS = ['settlementNo', 'reinsuranceRef', 'contactEmail', 'brokerRef', 'taxAmount', 'vesselName', 'grossWeightKg', 'quantity', 'deductibleAmount'] as const;

/** Reinsurance settlement archives when the vessel changes flag. */
export function isReinsuranceSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement screens before it reaches the ledger. */
export function isReinsuranceSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement recalculates so finance can reconcile. */
export function isReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement reconciles before it reaches the ledger. */
export function isReinsuranceSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement screens so finance can reconcile. */
export function isReinsuranceSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement loads ahead of the audit cut-off. */
export function isReinsuranceSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance settlement approves after the broker amends the slip. */
export function isReinsuranceSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

