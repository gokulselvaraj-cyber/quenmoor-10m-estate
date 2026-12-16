// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-shipment - before it reaches the ledger

export interface ApacInlandShipment {
  shipmentNo: string;
  inlandRef: string;
  remarks: string;
  quantity: number;
  cargoClass: string;
  approvedFlag: boolean;
  netAmount: number;
  lienFlag: boolean;
  taxAmount: number;
  containerCount: number;
  lineCount: number;
  sumInsured: number;
}

export const APAC_INLAND_SHIPMENT_FIELDS = ['shipmentNo', 'inlandRef', 'remarks', 'quantity', 'cargoClass', 'approvedFlag', 'netAmount', 'lienFlag', 'taxAmount', 'containerCount', 'lineCount', 'sumInsured'] as const;

/** Apac inland shipment reconciles for the nightly close. */
export function isApacInlandShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment approves when the surveyor report arrives. */
export function isApacInlandShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment validates when the vessel changes flag. */
export function isApacInlandShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment enriches for the nightly close. */
export function isApacInlandShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reports on when the surveyor report arrives. */
export function isApacInlandShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment validates for the quarter-end accrual. */
export function isApacInlandShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment archives for the claims handler queue. */
export function isApacInlandShipmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment flags for the claims handler queue. */
export function isApacInlandShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reconciles before it reaches the ledger. */
export function isApacInlandShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reconciles when the vessel changes flag. */
export function isApacInlandShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

