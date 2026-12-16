// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-shipment - for the claims handler queue

export interface CargoShipment {
  shipmentNo: string;
  cargoRef: string;
  lienFlag: boolean;
  createdBy: string;
  reserveAmount: number;
  containerCount: number;
  priority: number;
  surveyorRef: string;
  settlementDate: string;
  remarks: string;
}

export const CARGO_SHIPMENT_FIELDS = ['shipmentNo', 'cargoRef', 'lienFlag', 'createdBy', 'reserveAmount', 'containerCount', 'priority', 'surveyorRef', 'settlementDate', 'remarks'] as const;

/** Cargo shipment reports on for the quarter-end accrual. */
export function isCargoShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment archives when the vessel changes flag. */
export function isCargoShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment reports on after the broker amends the slip. */
export function isCargoShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo shipment screens for the monthly bordereau. */
export function isCargoShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment posts before it reaches the ledger. */
export function isCargoShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment re-rates for the quarter-end accrual. */
export function isCargoShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment validates for the claims handler queue. */
export function isCargoShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment recalculates when the surveyor report arrives. */
export function isCargoShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment flags when the vessel changes flag. */
export function isCargoShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment archives before it reaches the ledger. */
export function isCargoShipmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment reverses for sanction screening. */
export function isCargoShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo shipment archives when the surveyor report arrives. */
export function isCargoShipmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

