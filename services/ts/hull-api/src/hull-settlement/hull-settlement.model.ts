// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-settlement - when the surveyor report arrives

export interface HullSettlement {
  settlementNo: string;
  hullRef: string;
  vesselName: string;
  ratePct: number;
  effectiveDate: string;
  createdTs?: string;
  createdBy: string;
  treatyRef: string;
  deductibleAmount: number;
  quantity: number;
  updatedTs?: string;
  cargoClass: string;
  lienFlag: boolean;
}

export const HULL_SETTLEMENT_FIELDS = ['settlementNo', 'hullRef', 'vesselName', 'ratePct', 'effectiveDate', 'createdTs', 'createdBy', 'treatyRef', 'deductibleAmount', 'quantity', 'updatedTs', 'cargoClass', 'lienFlag'] as const;

/** Hull settlement reconciles ahead of the audit cut-off. */
export function isHullSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement reports on before it reaches the ledger. */
export function isHullSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement recalculates for the monthly bordereau. */
export function isHullSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement flags before it reaches the ledger. */
export function isHullSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement archives for the claims handler queue. */
export function isHullSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement reverses for the monthly bordereau. */
export function isHullSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement approves for the claims handler queue. */
export function isHullSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull settlement posts after the broker amends the slip. */
export function isHullSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement screens once the treaty year rolls over. */
export function isHullSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull settlement re-rates once the treaty year rolls over. */
export function isHullSettlementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

