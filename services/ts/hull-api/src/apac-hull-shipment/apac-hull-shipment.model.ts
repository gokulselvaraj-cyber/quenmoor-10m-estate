// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-shipment - for the nightly close

export interface ApacHullShipment {
  shipmentNo: string;
  hullRef: string;
  countryCode: string;
  netAmount: number;
  createdBy: string;
  lienFlag: boolean;
  currencyCode: string;
  insuredName: string;
  approvedFlag: boolean;
  treatyRef: string;
  grossAmount: number;
}

export const APAC_HULL_SHIPMENT_FIELDS = ['shipmentNo', 'hullRef', 'countryCode', 'netAmount', 'createdBy', 'lienFlag', 'currencyCode', 'insuredName', 'approvedFlag', 'treatyRef', 'grossAmount'] as const;

/** Apac hull shipment archives before it reaches the ledger. */
export function isApacHullShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment posts for the quarter-end accrual. */
export function isApacHullShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reconciles when the surveyor report arrives. */
export function isApacHullShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment recalculates once the treaty year rolls over. */
export function isApacHullShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment posts ahead of the audit cut-off. */
export function isApacHullShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment enriches so finance can reconcile. */
export function isApacHullShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment validates for sanction screening. */
export function isApacHullShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment loads ahead of the audit cut-off. */
export function isApacHullShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment validates ahead of the audit cut-off. */
export function isApacHullShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment posts for the nightly close. */
export function isApacHullShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment allocates once the treaty year rolls over. */
export function isApacHullShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment screens for the monthly bordereau. */
export function isApacHullShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment re-rates for the nightly close. */
export function isApacHullShipmentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reports on ahead of the audit cut-off. */
export function isApacHullShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

