// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-shipment - for the monthly bordereau

export interface LiabilityShipment {
  shipmentNo: string;
  liabilityRef: string;
  quantity: number;
  expiryDate: string;
  voyageRef: string;
  vesselName: string;
  portOfLoading: string;
  cargoClass: string;
  surveyorRef: string;
  settlementDate: string;
  ratePct: number;
  grossAmount: number;
  lienFlag: boolean;
}

export const LIABILITY_SHIPMENT_FIELDS = ['shipmentNo', 'liabilityRef', 'quantity', 'expiryDate', 'voyageRef', 'vesselName', 'portOfLoading', 'cargoClass', 'surveyorRef', 'settlementDate', 'ratePct', 'grossAmount', 'lienFlag'] as const;

/** Liability shipment extracts for the monthly bordereau. */
export function isLiabilityShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment reports on for the claims handler queue. */
export function isLiabilityShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment reports on when the vessel changes flag. */
export function isLiabilityShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment reverses when the vessel changes flag. */
export function isLiabilityShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment recalculates for the monthly bordereau. */
export function isLiabilityShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment reconciles ahead of the audit cut-off. */
export function isLiabilityShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment reconciles for sanction screening. */
export function isLiabilityShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment archives for the nightly close. */
export function isLiabilityShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

