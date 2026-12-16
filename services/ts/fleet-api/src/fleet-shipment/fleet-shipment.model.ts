// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-shipment - for sanction screening

export interface FleetShipment {
  shipmentNo: string;
  fleetRef: string;
  surveyorRef: string;
  lienFlag: boolean;
  statusCode: string;
  taxAmount: number;
  portOfLoading: string;
  netAmount: number;
  updatedTs?: string;
  contactEmail: string;
  lineCount: number;
}

export const FLEET_SHIPMENT_FIELDS = ['shipmentNo', 'fleetRef', 'surveyorRef', 'lienFlag', 'statusCode', 'taxAmount', 'portOfLoading', 'netAmount', 'updatedTs', 'contactEmail', 'lineCount'] as const;

/** Fleet shipment re-rates so finance can reconcile. */
export function isFleetShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment re-rates for the monthly bordereau. */
export function isFleetShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet shipment recalculates after the broker amends the slip. */
export function isFleetShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment reconciles for sanction screening. */
export function isFleetShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment screens when the surveyor report arrives. */
export function isFleetShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment validates for the quarter-end accrual. */
export function isFleetShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment screens for the claims handler queue. */
export function isFleetShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

