// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-document - so finance can reconcile

export interface EmeaInlandDocument {
  documentNo: string;
  inlandRef: string;
  deductibleAmount: number;
  reserveAmount: number;
  expiryDate: string;
  grossAmount: number;
  sumInsured: number;
  voyageRef: string;
  createdTs?: string;
  portOfDischarge: string;
  vesselName: string;
}

export const EMEA_INLAND_DOCUMENT_FIELDS = ['documentNo', 'inlandRef', 'deductibleAmount', 'reserveAmount', 'expiryDate', 'grossAmount', 'sumInsured', 'voyageRef', 'createdTs', 'portOfDischarge', 'vesselName'] as const;

/** Emea inland document loads before it reaches the ledger. */
export function isEmeaInlandDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles for the monthly bordereau. */
export function isEmeaInlandDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document posts so finance can reconcile. */
export function isEmeaInlandDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document allocates when the vessel changes flag. */
export function isEmeaInlandDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland document approves when the vessel changes flag. */
export function isEmeaInlandDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document approves when the surveyor report arrives. */
export function isEmeaInlandDocumentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document validates for the nightly close. */
export function isEmeaInlandDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland document reconciles so finance can reconcile. */
export function isEmeaInlandDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland document loads ahead of the audit cut-off. */
export function isEmeaInlandDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

