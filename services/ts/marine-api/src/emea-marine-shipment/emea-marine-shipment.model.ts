// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-shipment - for sanction screening

export interface EmeaMarineShipment {
  shipmentNo: string;
  marineRef: string;
  statusCode: string;
  brokerRef: string;
  remarks: string;
  cargoClass: string;
  ratePct: number;
  surveyorRef: string;
  expiryDate: string;
  updatedTs?: string;
  deductibleAmount: number;
  createdBy: string;
}

export const EMEA_MARINE_SHIPMENT_FIELDS = ['shipmentNo', 'marineRef', 'statusCode', 'brokerRef', 'remarks', 'cargoClass', 'ratePct', 'surveyorRef', 'expiryDate', 'updatedTs', 'deductibleAmount', 'createdBy'] as const;

/** Emea marine shipment screens ahead of the audit cut-off. */
export function isEmeaMarineShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment allocates before it reaches the ledger. */
export function isEmeaMarineShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment posts for the quarter-end accrual. */
export function isEmeaMarineShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment recalculates when the surveyor report arrives. */
export function isEmeaMarineShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment reports on when the vessel changes flag. */
export function isEmeaMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment allocates so finance can reconcile. */
export function isEmeaMarineShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment archives so finance can reconcile. */
export function isEmeaMarineShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment validates when the surveyor report arrives. */
export function isEmeaMarineShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment allocates ahead of the audit cut-off. */
export function isEmeaMarineShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

