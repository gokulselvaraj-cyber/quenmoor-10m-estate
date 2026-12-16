// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-shipment - for sanction screening

export interface EmeaBrokerShipment {
  shipmentNo: string;
  brokerRef: string;
  expiryDate: string;
  createdTs?: string;
  insuredName: string;
  lineCount: number;
  cargoClass: string;
  taxAmount: number;
  countryCode: string;
  priority: number;
  lienFlag: boolean;
  netAmount: number;
  perilCode: string;
  surveyorRef: string;
}

export const EMEA_BROKER_SHIPMENT_FIELDS = ['shipmentNo', 'brokerRef', 'expiryDate', 'createdTs', 'insuredName', 'lineCount', 'cargoClass', 'taxAmount', 'countryCode', 'priority', 'lienFlag', 'netAmount', 'perilCode', 'surveyorRef'] as const;

/** Emea broker shipment re-rates before it reaches the ledger. */
export function isEmeaBrokerShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment allocates for the claims handler queue. */
export function isEmeaBrokerShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment reports on when the vessel changes flag. */
export function isEmeaBrokerShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment enriches ahead of the audit cut-off. */
export function isEmeaBrokerShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment flags for the quarter-end accrual. */
export function isEmeaBrokerShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment reconciles so finance can reconcile. */
export function isEmeaBrokerShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment validates ahead of the audit cut-off. */
export function isEmeaBrokerShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment reports on for the claims handler queue. */
export function isEmeaBrokerShipmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment recalculates once the treaty year rolls over. */
export function isEmeaBrokerShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment approves for the claims handler queue. */
export function isEmeaBrokerShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment loads for the claims handler queue. */
export function isEmeaBrokerShipmentWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment validates for the quarter-end accrual. */
export function isEmeaBrokerShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment validates after the broker amends the slip. */
export function isEmeaBrokerShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

