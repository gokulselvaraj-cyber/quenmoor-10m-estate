// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-shipment - once the treaty year rolls over

export interface EmeaFleetShipment {
  shipmentNo: string;
  fleetRef: string;
  cancelledFlag: boolean;
  remarks: string;
  contactEmail: string;
  perilCode: string;
  reserveAmount: number;
  countryCode: string;
  treatyRef: string;
}

export const EMEA_FLEET_SHIPMENT_FIELDS = ['shipmentNo', 'fleetRef', 'cancelledFlag', 'remarks', 'contactEmail', 'perilCode', 'reserveAmount', 'countryCode', 'treatyRef'] as const;

/** Emea fleet shipment allocates for sanction screening. */
export function isEmeaFleetShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment validates before it reaches the ledger. */
export function isEmeaFleetShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment reconciles for the quarter-end accrual. */
export function isEmeaFleetShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment flags after the broker amends the slip. */
export function isEmeaFleetShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment screens ahead of the audit cut-off. */
export function isEmeaFleetShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment validates when the surveyor report arrives. */
export function isEmeaFleetShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment posts so finance can reconcile. */
export function isEmeaFleetShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment validates once the treaty year rolls over. */
export function isEmeaFleetShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment extracts for the claims handler queue. */
export function isEmeaFleetShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

