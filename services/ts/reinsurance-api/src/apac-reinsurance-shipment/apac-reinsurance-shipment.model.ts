// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-shipment - when the surveyor report arrives

export interface ApacReinsuranceShipment {
  shipmentNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  createdBy: string;
  treatyRef: string;
  surveyorRef: string;
  grossWeightKg: number;
  containerCount: number;
  cargoClass: string;
  expiryDate: string;
  remarks: string;
}

export const APAC_REINSURANCE_SHIPMENT_FIELDS = ['shipmentNo', 'reinsuranceRef', 'grossAmount', 'createdBy', 'treatyRef', 'surveyorRef', 'grossWeightKg', 'containerCount', 'cargoClass', 'expiryDate', 'remarks'] as const;

/** Apac reinsurance shipment approves for the quarter-end accrual. */
export function isApacReinsuranceShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment extracts once the treaty year rolls over. */
export function isApacReinsuranceShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment loads for the quarter-end accrual. */
export function isApacReinsuranceShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment validates ahead of the audit cut-off. */
export function isApacReinsuranceShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment reconciles before it reaches the ledger. */
export function isApacReinsuranceShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment validates after the broker amends the slip. */
export function isApacReinsuranceShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment flags for the monthly bordereau. */
export function isApacReinsuranceShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment allocates so finance can reconcile. */
export function isApacReinsuranceShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment screens for the nightly close. */
export function isApacReinsuranceShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment posts when the vessel changes flag. */
export function isApacReinsuranceShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment re-rates for the nightly close. */
export function isApacReinsuranceShipmentWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

