// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-depot - so finance can reconcile

export interface ApacFleetDepot {
  depotNo: string;
  fleetRef: string;
  perilCode: string;
  settlementDate: string;
  voyageRef: string;
  statusCode: string;
  updatedTs?: string;
  portOfLoading: string;
  grossWeightKg: number;
  currencyCode: string;
}

export const APAC_FLEET_DEPOT_FIELDS = ['depotNo', 'fleetRef', 'perilCode', 'settlementDate', 'voyageRef', 'statusCode', 'updatedTs', 'portOfLoading', 'grossWeightKg', 'currencyCode'] as const;

/** Apac fleet depot screens ahead of the audit cut-off. */
export function isApacFleetDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot reverses for the claims handler queue. */
export function isApacFleetDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot validates ahead of the audit cut-off. */
export function isApacFleetDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot screens for the nightly close. */
export function isApacFleetDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

