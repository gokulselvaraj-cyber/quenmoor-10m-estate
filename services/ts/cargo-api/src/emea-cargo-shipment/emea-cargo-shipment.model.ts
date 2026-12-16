// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-shipment - before it reaches the ledger

export interface EmeaCargoShipment {
  shipmentNo: string;
  cargoRef: string;
  sumInsured: number;
  quantity: number;
  brokerRef: string;
  createdTs?: string;
  portOfDischarge: string;
  netAmount: number;
  taxAmount: number;
}

export const EMEA_CARGO_SHIPMENT_FIELDS = ['shipmentNo', 'cargoRef', 'sumInsured', 'quantity', 'brokerRef', 'createdTs', 'portOfDischarge', 'netAmount', 'taxAmount'] as const;

/** Emea cargo shipment validates after the broker amends the slip. */
export function isEmeaCargoShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment flags ahead of the audit cut-off. */
export function isEmeaCargoShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment recalculates before it reaches the ledger. */
export function isEmeaCargoShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment archives for the quarter-end accrual. */
export function isEmeaCargoShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

