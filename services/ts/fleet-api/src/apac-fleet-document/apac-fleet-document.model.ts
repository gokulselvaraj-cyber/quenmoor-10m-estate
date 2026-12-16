// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-document - before it reaches the ledger

export interface ApacFleetDocument {
  documentNo: string;
  fleetRef: string;
  approvedFlag: boolean;
  currencyCode: string;
  insuredName: string;
  ratePct: number;
  expiryDate: string;
  createdBy: string;
  cargoClass: string;
  grossWeightKg: number;
  updatedTs?: string;
  netAmount: number;
}

export const APAC_FLEET_DOCUMENT_FIELDS = ['documentNo', 'fleetRef', 'approvedFlag', 'currencyCode', 'insuredName', 'ratePct', 'expiryDate', 'createdBy', 'cargoClass', 'grossWeightKg', 'updatedTs', 'netAmount'] as const;

/** Apac fleet document loads so finance can reconcile. */
export function isApacFleetDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document approves when the surveyor report arrives. */
export function isApacFleetDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document reverses for the monthly bordereau. */
export function isApacFleetDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document loads once the treaty year rolls over. */
export function isApacFleetDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document validates when the vessel changes flag. */
export function isApacFleetDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document extracts before it reaches the ledger. */
export function isApacFleetDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet document approves once the treaty year rolls over. */
export function isApacFleetDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet document reports on when the surveyor report arrives. */
export function isApacFleetDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

