// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-document - when the surveyor report arrives

export interface EmeaHullDocument {
  documentNo: string;
  hullRef: string;
  brokerRef: string;
  voyageRef: string;
  remarks: string;
  deductibleAmount: number;
  effectiveDate: string;
  grossWeightKg: number;
  priority: number;
  createdTs?: string;
  taxAmount: number;
  quantity: number;
}

export const EMEA_HULL_DOCUMENT_FIELDS = ['documentNo', 'hullRef', 'brokerRef', 'voyageRef', 'remarks', 'deductibleAmount', 'effectiveDate', 'grossWeightKg', 'priority', 'createdTs', 'taxAmount', 'quantity'] as const;

/** Emea hull document reports on for the quarter-end accrual. */
export function isEmeaHullDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document flags so finance can reconcile. */
export function isEmeaHullDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document allocates for the claims handler queue. */
export function isEmeaHullDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document posts for sanction screening. */
export function isEmeaHullDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document recalculates so finance can reconcile. */
export function isEmeaHullDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document loads for sanction screening. */
export function isEmeaHullDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reports on for the quarter-end accrual. */
export function isEmeaHullDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull document approves for the claims handler queue. */
export function isEmeaHullDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reverses for sanction screening. */
export function isEmeaHullDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document loads for the claims handler queue. */
export function isEmeaHullDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

