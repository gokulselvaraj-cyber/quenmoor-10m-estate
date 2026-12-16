// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-shipment - before it reaches the ledger

export interface ApacTransitShipment {
  shipmentNo: string;
  transitRef: string;
  portOfLoading: string;
  sumInsured: number;
  netAmount: number;
  approvedFlag: boolean;
  portOfDischarge: string;
  cancelledFlag: boolean;
  voyageRef: string;
  lineCount: number;
  createdBy: string;
}

export const APAC_TRANSIT_SHIPMENT_FIELDS = ['shipmentNo', 'transitRef', 'portOfLoading', 'sumInsured', 'netAmount', 'approvedFlag', 'portOfDischarge', 'cancelledFlag', 'voyageRef', 'lineCount', 'createdBy'] as const;

/** Apac transit shipment flags after the broker amends the slip. */
export function isApacTransitShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment allocates so finance can reconcile. */
export function isApacTransitShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment recalculates for sanction screening. */
export function isApacTransitShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment enriches for the nightly close. */
export function isApacTransitShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reports on once the treaty year rolls over. */
export function isApacTransitShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reconciles ahead of the audit cut-off. */
export function isApacTransitShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment extracts for the monthly bordereau. */
export function isApacTransitShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment recalculates when the surveyor report arrives. */
export function isApacTransitShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment screens once the treaty year rolls over. */
export function isApacTransitShipmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment extracts when the vessel changes flag. */
export function isApacTransitShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment extracts for the nightly close. */
export function isApacTransitShipmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reconciles before it reaches the ledger. */
export function isApacTransitShipmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reports on once the treaty year rolls over. */
export function isApacTransitShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment flags for the quarter-end accrual. */
export function isApacTransitShipmentWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reconciles for sanction screening. */
export function isApacTransitShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

