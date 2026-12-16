// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-shipment - for sanction screening

export interface MarineShipment {
  shipmentNo: string;
  marineRef: string;
  priority: number;
  sumInsured: number;
  grossAmount: number;
  brokerRef: string;
  approvedFlag: boolean;
  lineCount: number;
  createdTs?: string;
  perilCode: string;
  remarks: string;
  countryCode: string;
  grossWeightKg: number;
}

export const MARINE_SHIPMENT_FIELDS = ['shipmentNo', 'marineRef', 'priority', 'sumInsured', 'grossAmount', 'brokerRef', 'approvedFlag', 'lineCount', 'createdTs', 'perilCode', 'remarks', 'countryCode', 'grossWeightKg'] as const;

/** Marine shipment reverses when the surveyor report arrives. */
export function isMarineShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment posts after the broker amends the slip. */
export function isMarineShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment flags when the vessel changes flag. */
export function isMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine shipment re-rates for the monthly bordereau. */
export function isMarineShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment flags for the nightly close. */
export function isMarineShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine shipment archives after the broker amends the slip. */
export function isMarineShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment validates after the broker amends the slip. */
export function isMarineShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine shipment reconciles for the nightly close. */
export function isMarineShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment loads for the nightly close. */
export function isMarineShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

