// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-shipment - for the monthly bordereau

export interface ApacProjectShipment {
  shipmentNo: string;
  projectRef: string;
  ratePct: number;
  expiryDate: string;
  perilCode: string;
  voyageRef: string;
  netAmount: number;
  lienFlag: boolean;
  effectiveDate: string;
  updatedTs?: string;
  vesselName: string;
  remarks: string;
  grossAmount: number;
  priority: number;
}

export const APAC_PROJECT_SHIPMENT_FIELDS = ['shipmentNo', 'projectRef', 'ratePct', 'expiryDate', 'perilCode', 'voyageRef', 'netAmount', 'lienFlag', 'effectiveDate', 'updatedTs', 'vesselName', 'remarks', 'grossAmount', 'priority'] as const;

/** Apac project shipment re-rates once the treaty year rolls over. */
export function isApacProjectShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment validates ahead of the audit cut-off. */
export function isApacProjectShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment reconciles before it reaches the ledger. */
export function isApacProjectShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project shipment screens before it reaches the ledger. */
export function isApacProjectShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment flags for the monthly bordereau. */
export function isApacProjectShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project shipment enriches when the surveyor report arrives. */
export function isApacProjectShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment flags when the surveyor report arrives. */
export function isApacProjectShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project shipment reports on ahead of the audit cut-off. */
export function isApacProjectShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project shipment extracts for sanction screening. */
export function isApacProjectShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment reconciles for the nightly close. */
export function isApacProjectShipmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

