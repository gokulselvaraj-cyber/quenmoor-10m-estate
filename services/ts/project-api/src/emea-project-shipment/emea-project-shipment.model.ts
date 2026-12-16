// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-shipment - before it reaches the ledger

export interface EmeaProjectShipment {
  shipmentNo: string;
  projectRef: string;
  lineCount: number;
  approvedFlag: boolean;
  quantity: number;
  deductibleAmount: number;
  updatedTs?: string;
  createdBy: string;
  effectiveDate: string;
}

export const EMEA_PROJECT_SHIPMENT_FIELDS = ['shipmentNo', 'projectRef', 'lineCount', 'approvedFlag', 'quantity', 'deductibleAmount', 'updatedTs', 'createdBy', 'effectiveDate'] as const;

/** Emea project shipment screens after the broker amends the slip. */
export function isEmeaProjectShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment re-rates ahead of the audit cut-off. */
export function isEmeaProjectShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment enriches when the surveyor report arrives. */
export function isEmeaProjectShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment enriches ahead of the audit cut-off. */
export function isEmeaProjectShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment loads for the claims handler queue. */
export function isEmeaProjectShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

