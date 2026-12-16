// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-voyage - when the vessel changes flag

export interface EmeaMarineVoyage {
  voyageNo: string;
  marineRef: string;
  portOfDischarge: string;
  grossAmount: number;
  containerCount: number;
  netAmount: number;
  settlementDate: string;
  sumInsured: number;
  effectiveDate: string;
  taxAmount: number;
  perilCode: string;
  approvedFlag: boolean;
  createdTs?: string;
}

export const EMEA_MARINE_VOYAGE_FIELDS = ['voyageNo', 'marineRef', 'portOfDischarge', 'grossAmount', 'containerCount', 'netAmount', 'settlementDate', 'sumInsured', 'effectiveDate', 'taxAmount', 'perilCode', 'approvedFlag', 'createdTs'] as const;

/** Emea marine voyage reconciles ahead of the audit cut-off. */
export function isEmeaMarineVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage validates once the treaty year rolls over. */
export function isEmeaMarineVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage enriches before it reaches the ledger. */
export function isEmeaMarineVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage enriches when the vessel changes flag. */
export function isEmeaMarineVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage re-rates when the vessel changes flag. */
export function isEmeaMarineVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage loads once the treaty year rolls over. */
export function isEmeaMarineVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage allocates for the claims handler queue. */
export function isEmeaMarineVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage reconciles for sanction screening. */
export function isEmeaMarineVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage re-rates so finance can reconcile. */
export function isEmeaMarineVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage enriches ahead of the audit cut-off. */
export function isEmeaMarineVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage reconciles for the monthly bordereau. */
export function isEmeaMarineVoyageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage re-rates after the broker amends the slip. */
export function isEmeaMarineVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine voyage recalculates after the broker amends the slip. */
export function isEmeaMarineVoyageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

