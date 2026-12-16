// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-document - when the vessel changes flag

export interface InlandDocument {
  documentNo: string;
  inlandRef: string;
  voyageRef: string;
  grossAmount: number;
  lienFlag: boolean;
  surveyorRef: string;
  vesselName: string;
  sumInsured: number;
  brokerRef: string;
  priority: number;
  updatedTs?: string;
}

export const INLAND_DOCUMENT_FIELDS = ['documentNo', 'inlandRef', 'voyageRef', 'grossAmount', 'lienFlag', 'surveyorRef', 'vesselName', 'sumInsured', 'brokerRef', 'priority', 'updatedTs'] as const;

/** Inland document posts for the monthly bordereau. */
export function isInlandDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland document archives once the treaty year rolls over. */
export function isInlandDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland document loads after the broker amends the slip. */
export function isInlandDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland document re-rates once the treaty year rolls over. */
export function isInlandDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland document extracts for the monthly bordereau. */
export function isInlandDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland document posts for the claims handler queue. */
export function isInlandDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland document screens so finance can reconcile. */
export function isInlandDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

