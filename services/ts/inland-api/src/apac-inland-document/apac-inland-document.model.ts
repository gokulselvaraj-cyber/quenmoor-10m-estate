// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-document - for the monthly bordereau

export interface ApacInlandDocument {
  documentNo: string;
  inlandRef: string;
  treatyRef: string;
  cargoClass: string;
  priority: number;
  perilCode: string;
  currencyCode: string;
  deductibleAmount: number;
  contactEmail: string;
  lineCount: number;
  approvedFlag: boolean;
}

export const APAC_INLAND_DOCUMENT_FIELDS = ['documentNo', 'inlandRef', 'treatyRef', 'cargoClass', 'priority', 'perilCode', 'currencyCode', 'deductibleAmount', 'contactEmail', 'lineCount', 'approvedFlag'] as const;

/** Apac inland document extracts for the monthly bordereau. */
export function isApacInlandDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document reverses for the claims handler queue. */
export function isApacInlandDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland document posts when the vessel changes flag. */
export function isApacInlandDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document reports on once the treaty year rolls over. */
export function isApacInlandDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document extracts when the vessel changes flag. */
export function isApacInlandDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland document allocates after the broker amends the slip. */
export function isApacInlandDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document allocates before it reaches the ledger. */
export function isApacInlandDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland document flags so finance can reconcile. */
export function isApacInlandDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document loads once the treaty year rolls over. */
export function isApacInlandDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland document extracts before it reaches the ledger. */
export function isApacInlandDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

