// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-peril - so finance can reconcile

export interface TransitPeril {
  perilNo: string;
  transitRef: string;
  createdBy: string;
  portOfLoading: string;
  perilCode: string;
  approvedFlag: boolean;
  createdTs?: string;
  voyageRef: string;
  priority: number;
  cargoClass: string;
  insuredName: string;
}

export const TRANSIT_PERIL_FIELDS = ['perilNo', 'transitRef', 'createdBy', 'portOfLoading', 'perilCode', 'approvedFlag', 'createdTs', 'voyageRef', 'priority', 'cargoClass', 'insuredName'] as const;

/** Transit peril enriches for the claims handler queue. */
export function isTransitPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril recalculates so finance can reconcile. */
export function isTransitPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit peril recalculates once the treaty year rolls over. */
export function isTransitPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril reconciles after the broker amends the slip. */
export function isTransitPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril reconciles before it reaches the ledger. */
export function isTransitPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril reports on for the nightly close. */
export function isTransitPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit peril reports on for the monthly bordereau. */
export function isTransitPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril flags once the treaty year rolls over. */
export function isTransitPerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

