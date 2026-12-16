// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-shipment - for the claims handler queue

export interface EmeaReinsuranceShipment {
  shipmentNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  createdBy: string;
  createdTs?: string;
  perilCode: string;
  netAmount: number;
  currencyCode: string;
  statusCode: string;
  portOfLoading: string;
  vesselName: string;
  brokerRef: string;
}

export const EMEA_REINSURANCE_SHIPMENT_FIELDS = ['shipmentNo', 'reinsuranceRef', 'grossAmount', 'createdBy', 'createdTs', 'perilCode', 'netAmount', 'currencyCode', 'statusCode', 'portOfLoading', 'vesselName', 'brokerRef'] as const;

/** Emea reinsurance shipment archives for the monthly bordereau. */
export function isEmeaReinsuranceShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment validates after the broker amends the slip. */
export function isEmeaReinsuranceShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment reconciles before it reaches the ledger. */
export function isEmeaReinsuranceShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment posts for the quarter-end accrual. */
export function isEmeaReinsuranceShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives for the nightly close. */
export function isEmeaReinsuranceShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives for the nightly close. */
export function isEmeaReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment flags ahead of the audit cut-off. */
export function isEmeaReinsuranceShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment loads once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment posts ahead of the audit cut-off. */
export function isEmeaReinsuranceShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

