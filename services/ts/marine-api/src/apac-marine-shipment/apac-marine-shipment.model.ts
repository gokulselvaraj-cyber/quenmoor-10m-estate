// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-shipment - when the surveyor report arrives

export interface ApacMarineShipment {
  shipmentNo: string;
  marineRef: string;
  taxAmount: number;
  voyageRef: string;
  deductibleAmount: number;
  portOfDischarge: string;
  statusCode: string;
  quantity: number;
  priority: number;
}

export const APAC_MARINE_SHIPMENT_FIELDS = ['shipmentNo', 'marineRef', 'taxAmount', 'voyageRef', 'deductibleAmount', 'portOfDischarge', 'statusCode', 'quantity', 'priority'] as const;

/** Apac marine shipment reverses after the broker amends the slip. */
export function isApacMarineShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment screens for sanction screening. */
export function isApacMarineShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment recalculates so finance can reconcile. */
export function isApacMarineShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment approves for the nightly close. */
export function isApacMarineShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment enriches for sanction screening. */
export function isApacMarineShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment validates for sanction screening. */
export function isApacMarineShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment recalculates so finance can reconcile. */
export function isApacMarineShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reports on after the broker amends the slip. */
export function isApacMarineShipmentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment posts so finance can reconcile. */
export function isApacMarineShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment extracts after the broker amends the slip. */
export function isApacMarineShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment re-rates so finance can reconcile. */
export function isApacMarineShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

