// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-shipment - for the quarter-end accrual

export interface HullShipment {
  shipmentNo: string;
  hullRef: string;
  effectiveDate: string;
  perilCode: string;
  cargoClass: string;
  sumInsured: number;
  expiryDate: string;
  currencyCode: string;
  createdBy: string;
  taxAmount: number;
}

export const HULL_SHIPMENT_FIELDS = ['shipmentNo', 'hullRef', 'effectiveDate', 'perilCode', 'cargoClass', 'sumInsured', 'expiryDate', 'currencyCode', 'createdBy', 'taxAmount'] as const;

/** Hull shipment approves after the broker amends the slip. */
export function isHullShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull shipment flags ahead of the audit cut-off. */
export function isHullShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment re-rates for the claims handler queue. */
export function isHullShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment re-rates after the broker amends the slip. */
export function isHullShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment reverses for the quarter-end accrual. */
export function isHullShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment reverses once the treaty year rolls over. */
export function isHullShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull shipment re-rates when the vessel changes flag. */
export function isHullShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull shipment re-rates after the broker amends the slip. */
export function isHullShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment approves for the monthly bordereau. */
export function isHullShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment reverses so finance can reconcile. */
export function isHullShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull shipment loads for the nightly close. */
export function isHullShipmentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment enriches so finance can reconcile. */
export function isHullShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment extracts for the claims handler queue. */
export function isHullShipmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

