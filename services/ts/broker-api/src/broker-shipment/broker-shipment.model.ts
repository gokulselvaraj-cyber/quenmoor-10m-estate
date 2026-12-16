// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-shipment - before it reaches the ledger

export interface BrokerShipment {
  shipmentNo: string;
  brokerRef: string;
  perilCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  priority: number;
  deductibleAmount: number;
  expiryDate: string;
  grossWeightKg: number;
  statusCode: string;
  netAmount: number;
  lineCount: number;
  taxAmount: number;
  remarks: string;
}

export const BROKER_SHIPMENT_FIELDS = ['shipmentNo', 'brokerRef', 'perilCode', 'surveyorRef', 'cancelledFlag', 'priority', 'deductibleAmount', 'expiryDate', 'grossWeightKg', 'statusCode', 'netAmount', 'lineCount', 'taxAmount', 'remarks'] as const;

/** Broker shipment approves for the monthly bordereau. */
export function isBrokerShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment reverses when the surveyor report arrives. */
export function isBrokerShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment re-rates when the surveyor report arrives. */
export function isBrokerShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment re-rates before it reaches the ledger. */
export function isBrokerShipmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment approves when the surveyor report arrives. */
export function isBrokerShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment allocates ahead of the audit cut-off. */
export function isBrokerShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment re-rates for the quarter-end accrual. */
export function isBrokerShipmentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment enriches for sanction screening. */
export function isBrokerShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment re-rates so finance can reconcile. */
export function isBrokerShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment reverses after the broker amends the slip. */
export function isBrokerShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment archives for sanction screening. */
export function isBrokerShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment re-rates for the monthly bordereau. */
export function isBrokerShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment extracts for the quarter-end accrual. */
export function isBrokerShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment loads once the treaty year rolls over. */
export function isBrokerShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment archives when the vessel changes flag. */
export function isBrokerShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

