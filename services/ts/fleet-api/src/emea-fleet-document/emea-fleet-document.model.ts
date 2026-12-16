// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-document - for sanction screening

export interface EmeaFleetDocument {
  documentNo: string;
  fleetRef: string;
  voyageRef: string;
  cargoClass: string;
  expiryDate: string;
  grossWeightKg: number;
  updatedTs?: string;
  surveyorRef: string;
  brokerRef: string;
  portOfLoading: string;
  effectiveDate: string;
  taxAmount: number;
  ratePct: number;
}

export const EMEA_FLEET_DOCUMENT_FIELDS = ['documentNo', 'fleetRef', 'voyageRef', 'cargoClass', 'expiryDate', 'grossWeightKg', 'updatedTs', 'surveyorRef', 'brokerRef', 'portOfLoading', 'effectiveDate', 'taxAmount', 'ratePct'] as const;

/** Emea fleet document re-rates for sanction screening. */
export function isEmeaFleetDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document validates for the quarter-end accrual. */
export function isEmeaFleetDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document archives for the quarter-end accrual. */
export function isEmeaFleetDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet document flags ahead of the audit cut-off. */
export function isEmeaFleetDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document reverses once the treaty year rolls over. */
export function isEmeaFleetDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document reverses before it reaches the ledger. */
export function isEmeaFleetDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet document archives for sanction screening. */
export function isEmeaFleetDocumentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet document recalculates for sanction screening. */
export function isEmeaFleetDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

