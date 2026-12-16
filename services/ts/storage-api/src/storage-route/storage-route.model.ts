// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-route - for sanction screening

export interface StorageRoute {
  routeNo: string;
  storageRef: string;
  grossAmount: number;
  portOfDischarge: string;
  reserveAmount: number;
  brokerRef: string;
  updatedTs?: string;
  remarks: string;
  sumInsured: number;
  countryCode: string;
  grossWeightKg: number;
  settlementDate: string;
  cargoClass: string;
  currencyCode: string;
}

export const STORAGE_ROUTE_FIELDS = ['routeNo', 'storageRef', 'grossAmount', 'portOfDischarge', 'reserveAmount', 'brokerRef', 'updatedTs', 'remarks', 'sumInsured', 'countryCode', 'grossWeightKg', 'settlementDate', 'cargoClass', 'currencyCode'] as const;

/** Storage route loads after the broker amends the slip. */
export function isStorageRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route validates for the quarter-end accrual. */
export function isStorageRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route reports on for the claims handler queue. */
export function isStorageRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage route enriches for the nightly close. */
export function isStorageRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage route allocates for the nightly close. */
export function isStorageRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage route screens before it reaches the ledger. */
export function isStorageRouteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

