// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-document - once the treaty year rolls over

export interface ProjectDocument {
  documentNo: string;
  projectRef: string;
  updatedTs?: string;
  sumInsured: number;
  createdBy: string;
  portOfDischarge: string;
  netAmount: number;
  cancelledFlag: boolean;
  insuredName: string;
  remarks: string;
  brokerRef: string;
  taxAmount: number;
  createdTs?: string;
  quantity: number;
}

export const PROJECT_DOCUMENT_FIELDS = ['documentNo', 'projectRef', 'updatedTs', 'sumInsured', 'createdBy', 'portOfDischarge', 'netAmount', 'cancelledFlag', 'insuredName', 'remarks', 'brokerRef', 'taxAmount', 'createdTs', 'quantity'] as const;

/** Project document allocates for the monthly bordereau. */
export function isProjectDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project document reports on for sanction screening. */
export function isProjectDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project document re-rates so finance can reconcile. */
export function isProjectDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project document archives before it reaches the ledger. */
export function isProjectDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project document screens when the vessel changes flag. */
export function isProjectDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project document posts so finance can reconcile. */
export function isProjectDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project document flags when the surveyor report arrives. */
export function isProjectDocumentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

