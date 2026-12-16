// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-settlement - for the monthly bordereau

export interface ApacCargoSettlement {
  settlementNo: string;
  cargoRef: string;
  updatedTs?: string;
  currencyCode: string;
  lineCount: number;
  sumInsured: number;
  ratePct: number;
  treatyRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
  netAmount: number;
  portOfDischarge: string;
  deductibleAmount: number;
}

export const APAC_CARGO_SETTLEMENT_FIELDS = ['settlementNo', 'cargoRef', 'updatedTs', 'currencyCode', 'lineCount', 'sumInsured', 'ratePct', 'treatyRef', 'approvedFlag', 'reserveAmount', 'netAmount', 'portOfDischarge', 'deductibleAmount'] as const;

/** Apac cargo settlement archives when the vessel changes flag. */
export function isApacCargoSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement enriches for the monthly bordereau. */
export function isApacCargoSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement validates once the treaty year rolls over. */
export function isApacCargoSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement validates ahead of the audit cut-off. */
export function isApacCargoSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement reports on before it reaches the ledger. */
export function isApacCargoSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement allocates before it reaches the ledger. */
export function isApacCargoSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo settlement allocates before it reaches the ledger. */
export function isApacCargoSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

