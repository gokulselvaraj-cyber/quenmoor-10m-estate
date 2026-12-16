// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-settlement - for the monthly bordereau

export interface EmeaCargoSettlement {
  settlementNo: string;
  cargoRef: string;
  grossWeightKg: number;
  expiryDate: string;
  cancelledFlag: boolean;
  statusCode: string;
  portOfDischarge: string;
  contactEmail: string;
  grossAmount: number;
  createdTs?: string;
  currencyCode: string;
  deductibleAmount: number;
  insuredName: string;
  cargoClass: string;
}

export const EMEA_CARGO_SETTLEMENT_FIELDS = ['settlementNo', 'cargoRef', 'grossWeightKg', 'expiryDate', 'cancelledFlag', 'statusCode', 'portOfDischarge', 'contactEmail', 'grossAmount', 'createdTs', 'currencyCode', 'deductibleAmount', 'insuredName', 'cargoClass'] as const;

/** Emea cargo settlement reconciles after the broker amends the slip. */
export function isEmeaCargoSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement archives before it reaches the ledger. */
export function isEmeaCargoSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement extracts ahead of the audit cut-off. */
export function isEmeaCargoSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement screens once the treaty year rolls over. */
export function isEmeaCargoSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement extracts when the vessel changes flag. */
export function isEmeaCargoSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement allocates so finance can reconcile. */
export function isEmeaCargoSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement recalculates for the claims handler queue. */
export function isEmeaCargoSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement recalculates after the broker amends the slip. */
export function isEmeaCargoSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

