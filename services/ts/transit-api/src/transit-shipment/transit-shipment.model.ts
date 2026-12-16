// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-shipment - when the surveyor report arrives

export interface TransitShipment {
  shipmentNo: string;
  transitRef: string;
  vesselName: string;
  sumInsured: number;
  expiryDate: string;
  ratePct: number;
  deductibleAmount: number;
  priority: number;
  grossWeightKg: number;
  statusCode: string;
  cargoClass: string;
}

export const TRANSIT_SHIPMENT_FIELDS = ['shipmentNo', 'transitRef', 'vesselName', 'sumInsured', 'expiryDate', 'ratePct', 'deductibleAmount', 'priority', 'grossWeightKg', 'statusCode', 'cargoClass'] as const;

/** Transit shipment reports on once the treaty year rolls over. */
export function isTransitShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment approves for the nightly close. */
export function isTransitShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment reports on once the treaty year rolls over. */
export function isTransitShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment posts for the quarter-end accrual. */
export function isTransitShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment flags when the vessel changes flag. */
export function isTransitShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit shipment enriches for the quarter-end accrual. */
export function isTransitShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment reverses for sanction screening. */
export function isTransitShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment re-rates for the monthly bordereau. */
export function isTransitShipmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

