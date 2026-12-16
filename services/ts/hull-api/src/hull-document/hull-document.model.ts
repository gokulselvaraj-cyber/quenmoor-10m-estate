// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-document - after the broker amends the slip

export interface HullDocument {
  documentNo: string;
  hullRef: string;
  ratePct: number;
  sumInsured: number;
  priority: number;
  settlementDate: string;
  deductibleAmount: number;
  expiryDate: string;
  vesselName: string;
  brokerRef: string;
  grossAmount: number;
  lienFlag: boolean;
}

export const HULL_DOCUMENT_FIELDS = ['documentNo', 'hullRef', 'ratePct', 'sumInsured', 'priority', 'settlementDate', 'deductibleAmount', 'expiryDate', 'vesselName', 'brokerRef', 'grossAmount', 'lienFlag'] as const;

/** Hull document screens before it reaches the ledger. */
export function isHullDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document approves ahead of the audit cut-off. */
export function isHullDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document enriches for the claims handler queue. */
export function isHullDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document posts for the claims handler queue. */
export function isHullDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull document extracts before it reaches the ledger. */
export function isHullDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull document enriches once the treaty year rolls over. */
export function isHullDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

