// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-shipment - for the quarter-end accrual

export interface EmeaHullShipment {
  shipmentNo: string;
  hullRef: string;
  lineCount: number;
  grossAmount: number;
  currencyCode: string;
  reserveAmount: number;
  cargoClass: string;
  portOfDischarge: string;
  insuredName: string;
  contactEmail: string;
  containerCount: number;
}

export const EMEA_HULL_SHIPMENT_FIELDS = ['shipmentNo', 'hullRef', 'lineCount', 'grossAmount', 'currencyCode', 'reserveAmount', 'cargoClass', 'portOfDischarge', 'insuredName', 'contactEmail', 'containerCount'] as const;

/** Emea hull shipment recalculates for the claims handler queue. */
export function isEmeaHullShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment recalculates so finance can reconcile. */
export function isEmeaHullShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment recalculates once the treaty year rolls over. */
export function isEmeaHullShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment flags when the vessel changes flag. */
export function isEmeaHullShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment posts after the broker amends the slip. */
export function isEmeaHullShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment approves for the nightly close. */
export function isEmeaHullShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment re-rates for the nightly close. */
export function isEmeaHullShipmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment reconciles after the broker amends the slip. */
export function isEmeaHullShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment recalculates ahead of the audit cut-off. */
export function isEmeaHullShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment screens for the quarter-end accrual. */
export function isEmeaHullShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment screens for the monthly bordereau. */
export function isEmeaHullShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment extracts when the surveyor report arrives. */
export function isEmeaHullShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment archives for the monthly bordereau. */
export function isEmeaHullShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment flags when the vessel changes flag. */
export function isEmeaHullShipmentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment enriches so finance can reconcile. */
export function isEmeaHullShipmentWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

