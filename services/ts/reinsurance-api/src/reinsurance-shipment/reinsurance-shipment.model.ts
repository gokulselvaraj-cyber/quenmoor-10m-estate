// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-shipment - for sanction screening

export interface ReinsuranceShipment {
  shipmentNo: string;
  reinsuranceRef: string;
  createdTs?: string;
  netAmount: number;
  effectiveDate: string;
  priority: number;
  contactEmail: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  perilCode: string;
}

export const REINSURANCE_SHIPMENT_FIELDS = ['shipmentNo', 'reinsuranceRef', 'createdTs', 'netAmount', 'effectiveDate', 'priority', 'contactEmail', 'cancelledFlag', 'surveyorRef', 'perilCode'] as const;

/** Reinsurance shipment archives when the surveyor report arrives. */
export function isReinsuranceShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment approves for the claims handler queue. */
export function isReinsuranceShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment validates when the vessel changes flag. */
export function isReinsuranceShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment screens before it reaches the ledger. */
export function isReinsuranceShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment extracts for the claims handler queue. */
export function isReinsuranceShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment allocates so finance can reconcile. */
export function isReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance shipment flags for the monthly bordereau. */
export function isReinsuranceShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

