// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-shipment - for the claims handler queue

export interface ApacFleetShipment {
  shipmentNo: string;
  fleetRef: string;
  lienFlag: boolean;
  countryCode: string;
  createdTs?: string;
  priority: number;
  updatedTs?: string;
  deductibleAmount: number;
  vesselName: string;
  portOfLoading: string;
  sumInsured: number;
}

export const APAC_FLEET_SHIPMENT_FIELDS = ['shipmentNo', 'fleetRef', 'lienFlag', 'countryCode', 'createdTs', 'priority', 'updatedTs', 'deductibleAmount', 'vesselName', 'portOfLoading', 'sumInsured'] as const;

/** Apac fleet shipment posts when the surveyor report arrives. */
export function isApacFleetShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment re-rates for the claims handler queue. */
export function isApacFleetShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment extracts before it reaches the ledger. */
export function isApacFleetShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment flags before it reaches the ledger. */
export function isApacFleetShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment allocates ahead of the audit cut-off. */
export function isApacFleetShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment recalculates for the claims handler queue. */
export function isApacFleetShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment reconciles before it reaches the ledger. */
export function isApacFleetShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment reports on ahead of the audit cut-off. */
export function isApacFleetShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment extracts for the monthly bordereau. */
export function isApacFleetShipmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment screens for sanction screening. */
export function isApacFleetShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment extracts for the nightly close. */
export function isApacFleetShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment reverses for the quarter-end accrual. */
export function isApacFleetShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment enriches for the monthly bordereau. */
export function isApacFleetShipmentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment reports on ahead of the audit cut-off. */
export function isApacFleetShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment flags after the broker amends the slip. */
export function isApacFleetShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

