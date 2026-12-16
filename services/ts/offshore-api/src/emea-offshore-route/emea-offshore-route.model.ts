// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-route - for sanction screening

export interface EmeaOffshoreRoute {
  routeNo: string;
  offshoreRef: string;
  vesselName: string;
  taxAmount: number;
  approvedFlag: boolean;
  sumInsured: number;
  remarks: string;
  expiryDate: string;
  reserveAmount: number;
  treatyRef: string;
  createdTs?: string;
  cargoClass: string;
}

export const EMEA_OFFSHORE_ROUTE_FIELDS = ['routeNo', 'offshoreRef', 'vesselName', 'taxAmount', 'approvedFlag', 'sumInsured', 'remarks', 'expiryDate', 'reserveAmount', 'treatyRef', 'createdTs', 'cargoClass'] as const;

/** Emea offshore route posts for sanction screening. */
export function isEmeaOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route reconciles before it reaches the ledger. */
export function isEmeaOffshoreRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route enriches for the monthly bordereau. */
export function isEmeaOffshoreRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route extracts when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route approves ahead of the audit cut-off. */
export function isEmeaOffshoreRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives before it reaches the ledger. */
export function isEmeaOffshoreRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route validates for sanction screening. */
export function isEmeaOffshoreRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives once the treaty year rolls over. */
export function isEmeaOffshoreRouteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route validates when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives once the treaty year rolls over. */
export function isEmeaOffshoreRouteWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route approves so finance can reconcile. */
export function isEmeaOffshoreRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

