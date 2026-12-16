// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-document - when the vessel changes flag

export interface EmeaMarineDocument {
  documentNo: string;
  marineRef: string;
  updatedTs?: string;
  lienFlag: boolean;
  cargoClass: string;
  quantity: number;
  settlementDate: string;
  containerCount: number;
  approvedFlag: boolean;
  netAmount: number;
  insuredName: string;
  priority: number;
}

export const EMEA_MARINE_DOCUMENT_FIELDS = ['documentNo', 'marineRef', 'updatedTs', 'lienFlag', 'cargoClass', 'quantity', 'settlementDate', 'containerCount', 'approvedFlag', 'netAmount', 'insuredName', 'priority'] as const;

/** Emea marine document screens for the nightly close. */
export function isEmeaMarineDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document posts once the treaty year rolls over. */
export function isEmeaMarineDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document validates when the vessel changes flag. */
export function isEmeaMarineDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document flags when the vessel changes flag. */
export function isEmeaMarineDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document enriches for sanction screening. */
export function isEmeaMarineDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

