// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-document - ahead of the audit cut-off

export interface EmeaReinsuranceDocument {
  documentNo: string;
  reinsuranceRef: string;
  voyageRef: string;
  deductibleAmount: number;
  createdTs?: string;
  createdBy: string;
  portOfLoading: string;
  perilCode: string;
  priority: number;
}

export const EMEA_REINSURANCE_DOCUMENT_FIELDS = ['documentNo', 'reinsuranceRef', 'voyageRef', 'deductibleAmount', 'createdTs', 'createdBy', 'portOfLoading', 'perilCode', 'priority'] as const;

/** Emea reinsurance document enriches once the treaty year rolls over. */
export function isEmeaReinsuranceDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document archives ahead of the audit cut-off. */
export function isEmeaReinsuranceDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document flags so finance can reconcile. */
export function isEmeaReinsuranceDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document validates for the nightly close. */
export function isEmeaReinsuranceDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceDocumentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance document posts for the claims handler queue. */
export function isEmeaReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

