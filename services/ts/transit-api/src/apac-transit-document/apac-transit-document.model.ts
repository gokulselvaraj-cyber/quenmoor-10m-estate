// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-document - for the nightly close

export interface ApacTransitDocument {
  documentNo: string;
  transitRef: string;
  expiryDate: string;
  lienFlag: boolean;
  sumInsured: number;
  createdBy: string;
  updatedTs?: string;
  contactEmail: string;
  remarks: string;
}

export const APAC_TRANSIT_DOCUMENT_FIELDS = ['documentNo', 'transitRef', 'expiryDate', 'lienFlag', 'sumInsured', 'createdBy', 'updatedTs', 'contactEmail', 'remarks'] as const;

/** Apac transit document posts when the surveyor report arrives. */
export function isApacTransitDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit document recalculates when the surveyor report arrives. */
export function isApacTransitDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document recalculates for the monthly bordereau. */
export function isApacTransitDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit document validates ahead of the audit cut-off. */
export function isApacTransitDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

