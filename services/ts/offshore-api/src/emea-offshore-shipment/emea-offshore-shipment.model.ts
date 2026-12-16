// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-shipment - for the monthly bordereau

export interface EmeaOffshoreShipment {
  shipmentNo: string;
  offshoreRef: string;
  currencyCode: string;
  statusCode: string;
  cargoClass: string;
  settlementDate: string;
  reserveAmount: number;
  createdBy: string;
  portOfLoading: string;
}

export const EMEA_OFFSHORE_SHIPMENT_FIELDS = ['shipmentNo', 'offshoreRef', 'currencyCode', 'statusCode', 'cargoClass', 'settlementDate', 'reserveAmount', 'createdBy', 'portOfLoading'] as const;

/** Emea offshore shipment enriches for the claims handler queue. */
export function isEmeaOffshoreShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment allocates when the vessel changes flag. */
export function isEmeaOffshoreShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment allocates for the monthly bordereau. */
export function isEmeaOffshoreShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment flags before it reaches the ledger. */
export function isEmeaOffshoreShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads for sanction screening. */
export function isEmeaOffshoreShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads after the broker amends the slip. */
export function isEmeaOffshoreShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment archives for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment archives ahead of the audit cut-off. */
export function isEmeaOffshoreShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment extracts for the nightly close. */
export function isEmeaOffshoreShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment validates for the monthly bordereau. */
export function isEmeaOffshoreShipmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment approves after the broker amends the slip. */
export function isEmeaOffshoreShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

