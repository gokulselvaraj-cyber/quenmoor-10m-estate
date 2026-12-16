// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-shipment - for the claims handler queue

export interface EmeaInlandShipment {
  shipmentNo: string;
  inlandRef: string;
  taxAmount: number;
  vesselName: string;
  deductibleAmount: number;
  treatyRef: string;
  effectiveDate: string;
  brokerRef: string;
  perilCode: string;
  insuredName: string;
  updatedTs?: string;
  portOfDischarge: string;
}

export const EMEA_INLAND_SHIPMENT_FIELDS = ['shipmentNo', 'inlandRef', 'taxAmount', 'vesselName', 'deductibleAmount', 'treatyRef', 'effectiveDate', 'brokerRef', 'perilCode', 'insuredName', 'updatedTs', 'portOfDischarge'] as const;

/** Emea inland shipment re-rates once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reconciles before it reaches the ledger. */
export function isEmeaInlandShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment approves when the surveyor report arrives. */
export function isEmeaInlandShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reverses for sanction screening. */
export function isEmeaInlandShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment flags once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment enriches after the broker amends the slip. */
export function isEmeaInlandShipmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reverses before it reaches the ledger. */
export function isEmeaInlandShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment enriches when the surveyor report arrives. */
export function isEmeaInlandShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment posts for the nightly close. */
export function isEmeaInlandShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment screens so finance can reconcile. */
export function isEmeaInlandShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reverses ahead of the audit cut-off. */
export function isEmeaInlandShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment allocates after the broker amends the slip. */
export function isEmeaInlandShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reports on ahead of the audit cut-off. */
export function isEmeaInlandShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates for the nightly close. */
export function isEmeaInlandShipmentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

