// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-shipment - for the monthly bordereau

export interface EmeaStorageShipment {
  shipmentNo: string;
  storageRef: string;
  portOfDischarge: string;
  containerCount: number;
  grossWeightKg: number;
  reserveAmount: number;
  settlementDate: string;
  surveyorRef: string;
  createdTs?: string;
  taxAmount: number;
  voyageRef: string;
  effectiveDate: string;
}

export const EMEA_STORAGE_SHIPMENT_FIELDS = ['shipmentNo', 'storageRef', 'portOfDischarge', 'containerCount', 'grossWeightKg', 'reserveAmount', 'settlementDate', 'surveyorRef', 'createdTs', 'taxAmount', 'voyageRef', 'effectiveDate'] as const;

/** Emea storage shipment allocates when the surveyor report arrives. */
export function isEmeaStorageShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment flags before it reaches the ledger. */
export function isEmeaStorageShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment extracts once the treaty year rolls over. */
export function isEmeaStorageShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment reports on for the quarter-end accrual. */
export function isEmeaStorageShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment validates for the claims handler queue. */
export function isEmeaStorageShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment loads when the surveyor report arrives. */
export function isEmeaStorageShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment screens after the broker amends the slip. */
export function isEmeaStorageShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment screens for the monthly bordereau. */
export function isEmeaStorageShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment allocates for the monthly bordereau. */
export function isEmeaStorageShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment recalculates for the monthly bordereau. */
export function isEmeaStorageShipmentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment posts for the nightly close. */
export function isEmeaStorageShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment validates for the nightly close. */
export function isEmeaStorageShipmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment extracts before it reaches the ledger. */
export function isEmeaStorageShipmentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment approves for sanction screening. */
export function isEmeaStorageShipmentWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

