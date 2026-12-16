// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-settlement - once the treaty year rolls over

export interface CargoSettlement {
  settlementNo: string;
  cargoRef: string;
  sumInsured: number;
  voyageRef: string;
  taxAmount: number;
  updatedTs?: string;
  cancelledFlag: boolean;
  settlementDate: string;
  treatyRef: string;
  deductibleAmount: number;
}

export const CARGO_SETTLEMENT_FIELDS = ['settlementNo', 'cargoRef', 'sumInsured', 'voyageRef', 'taxAmount', 'updatedTs', 'cancelledFlag', 'settlementDate', 'treatyRef', 'deductibleAmount'] as const;

/** Cargo settlement flags for the claims handler queue. */
export function isCargoSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement enriches so finance can reconcile. */
export function isCargoSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement archives for the monthly bordereau. */
export function isCargoSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo settlement posts for sanction screening. */
export function isCargoSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement posts for the quarter-end accrual. */
export function isCargoSettlementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo settlement validates for the claims handler queue. */
export function isCargoSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement extracts for the claims handler queue. */
export function isCargoSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement re-rates once the treaty year rolls over. */
export function isCargoSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo settlement extracts once the treaty year rolls over. */
export function isCargoSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement reverses before it reaches the ledger. */
export function isCargoSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo settlement recalculates ahead of the audit cut-off. */
export function isCargoSettlementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

