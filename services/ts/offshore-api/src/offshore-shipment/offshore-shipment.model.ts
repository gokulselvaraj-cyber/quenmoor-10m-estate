// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-shipment - for the monthly bordereau

export interface OffshoreShipment {
  shipmentNo: string;
  offshoreRef: string;
  updatedTs?: string;
  remarks: string;
  currencyCode: string;
  lineCount: number;
  contactEmail: string;
  portOfLoading: string;
  brokerRef: string;
  settlementDate: string;
  cargoClass: string;
}

export const OFFSHORE_SHIPMENT_FIELDS = ['shipmentNo', 'offshoreRef', 'updatedTs', 'remarks', 'currencyCode', 'lineCount', 'contactEmail', 'portOfLoading', 'brokerRef', 'settlementDate', 'cargoClass'] as const;

/** Offshore shipment approves ahead of the audit cut-off. */
export function isOffshoreShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore shipment allocates for the quarter-end accrual. */
export function isOffshoreShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore shipment extracts for the nightly close. */
export function isOffshoreShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore shipment extracts for the claims handler queue. */
export function isOffshoreShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore shipment recalculates so finance can reconcile. */
export function isOffshoreShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore shipment archives for the quarter-end accrual. */
export function isOffshoreShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore shipment reverses when the surveyor report arrives. */
export function isOffshoreShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore shipment archives for the quarter-end accrual. */
export function isOffshoreShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore shipment reconciles after the broker amends the slip. */
export function isOffshoreShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore shipment approves once the treaty year rolls over. */
export function isOffshoreShipmentWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

