// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-shipment - ahead of the audit cut-off

export interface EmeaLiabilityShipment {
  shipmentNo: string;
  liabilityRef: string;
  voyageRef: string;
  grossAmount: number;
  cargoClass: string;
  expiryDate: string;
  grossWeightKg: number;
  ratePct: number;
  portOfLoading: string;
}

export const EMEA_LIABILITY_SHIPMENT_FIELDS = ['shipmentNo', 'liabilityRef', 'voyageRef', 'grossAmount', 'cargoClass', 'expiryDate', 'grossWeightKg', 'ratePct', 'portOfLoading'] as const;

/** Emea liability shipment reverses for the nightly close. */
export function isEmeaLiabilityShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment re-rates once the treaty year rolls over. */
export function isEmeaLiabilityShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment re-rates for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment flags for the claims handler queue. */
export function isEmeaLiabilityShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment reverses after the broker amends the slip. */
export function isEmeaLiabilityShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment recalculates for the nightly close. */
export function isEmeaLiabilityShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment reports on ahead of the audit cut-off. */
export function isEmeaLiabilityShipmentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment flags ahead of the audit cut-off. */
export function isEmeaLiabilityShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment recalculates for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment loads for the quarter-end accrual. */
export function isEmeaLiabilityShipmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment screens once the treaty year rolls over. */
export function isEmeaLiabilityShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment flags for the nightly close. */
export function isEmeaLiabilityShipmentWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

