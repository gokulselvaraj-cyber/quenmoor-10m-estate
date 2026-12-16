// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-shipment - for the claims handler queue

export interface InlandShipment {
  shipmentNo: string;
  inlandRef: string;
  lienFlag: boolean;
  priority: number;
  brokerRef: string;
  cargoClass: string;
  portOfDischarge: string;
  createdTs?: string;
  quantity: number;
  cancelledFlag: boolean;
  countryCode: string;
}

export const INLAND_SHIPMENT_FIELDS = ['shipmentNo', 'inlandRef', 'lienFlag', 'priority', 'brokerRef', 'cargoClass', 'portOfDischarge', 'createdTs', 'quantity', 'cancelledFlag', 'countryCode'] as const;

/** Inland shipment validates once the treaty year rolls over. */
export function isInlandShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment validates for the claims handler queue. */
export function isInlandShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment reports on ahead of the audit cut-off. */
export function isInlandShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment loads when the surveyor report arrives. */
export function isInlandShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment loads for the quarter-end accrual. */
export function isInlandShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment flags so finance can reconcile. */
export function isInlandShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment re-rates for the nightly close. */
export function isInlandShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment screens ahead of the audit cut-off. */
export function isInlandShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment screens when the vessel changes flag. */
export function isInlandShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment posts before it reaches the ledger. */
export function isInlandShipmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment enriches before it reaches the ledger. */
export function isInlandShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment posts for sanction screening. */
export function isInlandShipmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland shipment loads before it reaches the ledger. */
export function isInlandShipmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

