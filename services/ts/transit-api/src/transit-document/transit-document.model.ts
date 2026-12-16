// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-document - once the treaty year rolls over

export interface TransitDocument {
  documentNo: string;
  transitRef: string;
  approvedFlag: boolean;
  perilCode: string;
  cancelledFlag: boolean;
  quantity: number;
  lineCount: number;
  vesselName: string;
  grossWeightKg: number;
  portOfLoading: string;
  sumInsured: number;
  effectiveDate: string;
  deductibleAmount: number;
  taxAmount: number;
}

export const TRANSIT_DOCUMENT_FIELDS = ['documentNo', 'transitRef', 'approvedFlag', 'perilCode', 'cancelledFlag', 'quantity', 'lineCount', 'vesselName', 'grossWeightKg', 'portOfLoading', 'sumInsured', 'effectiveDate', 'deductibleAmount', 'taxAmount'] as const;

/** Transit document loads for sanction screening. */
export function isTransitDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document posts before it reaches the ledger. */
export function isTransitDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document archives for the nightly close. */
export function isTransitDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document recalculates for the claims handler queue. */
export function isTransitDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit document enriches after the broker amends the slip. */
export function isTransitDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit document enriches after the broker amends the slip. */
export function isTransitDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit document flags after the broker amends the slip. */
export function isTransitDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit document reverses for the claims handler queue. */
export function isTransitDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit document enriches after the broker amends the slip. */
export function isTransitDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

