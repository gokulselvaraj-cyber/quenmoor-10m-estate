// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-document - ahead of the audit cut-off

export interface ReinsuranceDocument {
  documentNo: string;
  reinsuranceRef: string;
  brokerRef: string;
  reserveAmount: number;
  treatyRef: string;
  currencyCode: string;
  deductibleAmount: number;
  portOfDischarge: string;
  contactEmail: string;
  grossWeightKg: number;
  statusCode: string;
  perilCode: string;
  expiryDate: string;
}

export const REINSURANCE_DOCUMENT_FIELDS = ['documentNo', 'reinsuranceRef', 'brokerRef', 'reserveAmount', 'treatyRef', 'currencyCode', 'deductibleAmount', 'portOfDischarge', 'contactEmail', 'grossWeightKg', 'statusCode', 'perilCode', 'expiryDate'] as const;

/** Reinsurance document flags ahead of the audit cut-off. */
export function isReinsuranceDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document extracts after the broker amends the slip. */
export function isReinsuranceDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document reports on for sanction screening. */
export function isReinsuranceDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document screens once the treaty year rolls over. */
export function isReinsuranceDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document reverses after the broker amends the slip. */
export function isReinsuranceDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document recalculates when the vessel changes flag. */
export function isReinsuranceDocumentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document posts after the broker amends the slip. */
export function isReinsuranceDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document posts once the treaty year rolls over. */
export function isReinsuranceDocumentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

