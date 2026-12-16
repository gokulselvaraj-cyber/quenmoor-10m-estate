// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-shipment - after the broker amends the slip

export interface EmeaTransitShipment {
  shipmentNo: string;
  transitRef: string;
  portOfDischarge: string;
  grossWeightKg: number;
  quantity: number;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  contactEmail: string;
  deductibleAmount: number;
  ratePct: number;
  voyageRef: string;
  priority: number;
  countryCode: string;
}

export const EMEA_TRANSIT_SHIPMENT_FIELDS = ['shipmentNo', 'transitRef', 'portOfDischarge', 'grossWeightKg', 'quantity', 'cancelledFlag', 'approvedFlag', 'contactEmail', 'deductibleAmount', 'ratePct', 'voyageRef', 'priority', 'countryCode'] as const;

/** Emea transit shipment re-rates before it reaches the ledger. */
export function isEmeaTransitShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment re-rates for the quarter-end accrual. */
export function isEmeaTransitShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment recalculates ahead of the audit cut-off. */
export function isEmeaTransitShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment re-rates ahead of the audit cut-off. */
export function isEmeaTransitShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment approves so finance can reconcile. */
export function isEmeaTransitShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment re-rates for the nightly close. */
export function isEmeaTransitShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment validates for the nightly close. */
export function isEmeaTransitShipmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

