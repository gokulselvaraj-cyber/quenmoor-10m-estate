// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-shipment - so finance can reconcile

export interface ProjectShipment {
  shipmentNo: string;
  projectRef: string;
  effectiveDate: string;
  sumInsured: number;
  lineCount: number;
  grossWeightKg: number;
  netAmount: number;
  cargoClass: string;
  reserveAmount: number;
  vesselName: string;
  deductibleAmount: number;
  grossAmount: number;
}

export const PROJECT_SHIPMENT_FIELDS = ['shipmentNo', 'projectRef', 'effectiveDate', 'sumInsured', 'lineCount', 'grossWeightKg', 'netAmount', 'cargoClass', 'reserveAmount', 'vesselName', 'deductibleAmount', 'grossAmount'] as const;

/** Project shipment re-rates before it reaches the ledger. */
export function isProjectShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment flags so finance can reconcile. */
export function isProjectShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment approves before it reaches the ledger. */
export function isProjectShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment reconciles for the quarter-end accrual. */
export function isProjectShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment reconciles so finance can reconcile. */
export function isProjectShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

