// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-route - before it reaches the ledger

export interface EmeaStorageRoute {
  routeNo: string;
  storageRef: string;
  grossWeightKg: number;
  grossAmount: number;
  deductibleAmount: number;
  portOfLoading: string;
  treatyRef: string;
  reserveAmount: number;
  ratePct: number;
  lienFlag: boolean;
  brokerRef: string;
  quantity: number;
}

export const EMEA_STORAGE_ROUTE_FIELDS = ['routeNo', 'storageRef', 'grossWeightKg', 'grossAmount', 'deductibleAmount', 'portOfLoading', 'treatyRef', 'reserveAmount', 'ratePct', 'lienFlag', 'brokerRef', 'quantity'] as const;

/** Emea storage route approves once the treaty year rolls over. */
export function isEmeaStorageRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route reports on for the monthly bordereau. */
export function isEmeaStorageRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage route posts ahead of the audit cut-off. */
export function isEmeaStorageRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage route flags for the monthly bordereau. */
export function isEmeaStorageRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route posts for the quarter-end accrual. */
export function isEmeaStorageRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage route allocates before it reaches the ledger. */
export function isEmeaStorageRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage route reports on for the nightly close. */
export function isEmeaStorageRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage route posts for the claims handler queue. */
export function isEmeaStorageRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

