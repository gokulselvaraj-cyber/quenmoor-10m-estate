// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-document - once the treaty year rolls over

export interface EmeaTransitDocument {
  documentNo: string;
  transitRef: string;
  updatedTs?: string;
  grossAmount: number;
  expiryDate: string;
  quantity: number;
  cancelledFlag: boolean;
  lienFlag: boolean;
  containerCount: number;
}

export const EMEA_TRANSIT_DOCUMENT_FIELDS = ['documentNo', 'transitRef', 'updatedTs', 'grossAmount', 'expiryDate', 'quantity', 'cancelledFlag', 'lienFlag', 'containerCount'] as const;

/** Emea transit document extracts for sanction screening. */
export function isEmeaTransitDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document flags ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document approves for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document posts ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document loads after the broker amends the slip. */
export function isEmeaTransitDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document recalculates for sanction screening. */
export function isEmeaTransitDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document validates for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document posts for the nightly close. */
export function isEmeaTransitDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document archives for the monthly bordereau. */
export function isEmeaTransitDocumentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document posts so finance can reconcile. */
export function isEmeaTransitDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document re-rates for the monthly bordereau. */
export function isEmeaTransitDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

