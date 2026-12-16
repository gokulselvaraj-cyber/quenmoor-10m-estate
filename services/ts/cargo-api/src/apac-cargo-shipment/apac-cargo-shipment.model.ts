// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-shipment - ahead of the audit cut-off

export interface ApacCargoShipment {
  shipmentNo: string;
  cargoRef: string;
  settlementDate: string;
  currencyCode: string;
  portOfDischarge: string;
  insuredName: string;
  quantity: number;
  grossAmount: number;
  effectiveDate: string;
  brokerRef: string;
  voyageRef: string;
  updatedTs?: string;
  containerCount: number;
}

export const APAC_CARGO_SHIPMENT_FIELDS = ['shipmentNo', 'cargoRef', 'settlementDate', 'currencyCode', 'portOfDischarge', 'insuredName', 'quantity', 'grossAmount', 'effectiveDate', 'brokerRef', 'voyageRef', 'updatedTs', 'containerCount'] as const;

/** Apac cargo shipment approves before it reaches the ledger. */
export function isApacCargoShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment archives for the monthly bordereau. */
export function isApacCargoShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment reports on so finance can reconcile. */
export function isApacCargoShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment posts ahead of the audit cut-off. */
export function isApacCargoShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment validates for the quarter-end accrual. */
export function isApacCargoShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment validates for the nightly close. */
export function isApacCargoShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

