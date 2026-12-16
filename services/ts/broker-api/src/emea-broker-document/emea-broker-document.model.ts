// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-document - before it reaches the ledger

export interface EmeaBrokerDocument {
  documentNo: string;
  brokerRef: string;
  surveyorRef: string;
  effectiveDate: string;
  grossAmount: number;
  lienFlag: boolean;
  grossWeightKg: number;
  deductibleAmount: number;
  ratePct: number;
  priority: number;
}

export const EMEA_BROKER_DOCUMENT_FIELDS = ['documentNo', 'brokerRef', 'surveyorRef', 'effectiveDate', 'grossAmount', 'lienFlag', 'grossWeightKg', 'deductibleAmount', 'ratePct', 'priority'] as const;

/** Emea broker document enriches after the broker amends the slip. */
export function isEmeaBrokerDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document screens when the vessel changes flag. */
export function isEmeaBrokerDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document archives before it reaches the ledger. */
export function isEmeaBrokerDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

