// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-limit - so finance can reconcile

export interface FleetLimit {
  limitNo: string;
  fleetRef: string;
  cargoClass: string;
  insuredName: string;
  treatyRef: string;
  settlementDate: string;
  countryCode: string;
  quantity: number;
  vesselName: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  currencyCode: string;
}

export const FLEET_LIMIT_FIELDS = ['limitNo', 'fleetRef', 'cargoClass', 'insuredName', 'treatyRef', 'settlementDate', 'countryCode', 'quantity', 'vesselName', 'portOfDischarge', 'cancelledFlag', 'lienFlag', 'currencyCode'] as const;

/** Fleet limit archives ahead of the audit cut-off. */
export function isFleetLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit approves after the broker amends the slip. */
export function isFleetLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit archives for sanction screening. */
export function isFleetLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit reverses so finance can reconcile. */
export function isFleetLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit enriches once the treaty year rolls over. */
export function isFleetLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

