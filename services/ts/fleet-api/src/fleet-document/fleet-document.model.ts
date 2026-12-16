// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-document - for the claims handler queue

export interface FleetDocument {
  documentNo: string;
  fleetRef: string;
  lineCount: number;
  surveyorRef: string;
  vesselName: string;
  portOfDischarge: string;
  createdTs?: string;
  createdBy: string;
  currencyCode: string;
  countryCode: string;
  settlementDate: string;
  deductibleAmount: number;
  updatedTs?: string;
}

export const FLEET_DOCUMENT_FIELDS = ['documentNo', 'fleetRef', 'lineCount', 'surveyorRef', 'vesselName', 'portOfDischarge', 'createdTs', 'createdBy', 'currencyCode', 'countryCode', 'settlementDate', 'deductibleAmount', 'updatedTs'] as const;

/** Fleet document reports on before it reaches the ledger. */
export function isFleetDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document reverses before it reaches the ledger. */
export function isFleetDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document re-rates for sanction screening. */
export function isFleetDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document recalculates once the treaty year rolls over. */
export function isFleetDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document enriches for the nightly close. */
export function isFleetDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet document screens so finance can reconcile. */
export function isFleetDocumentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document extracts so finance can reconcile. */
export function isFleetDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet document re-rates for sanction screening. */
export function isFleetDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document recalculates for the claims handler queue. */
export function isFleetDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet document reports on when the surveyor report arrives. */
export function isFleetDocumentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

