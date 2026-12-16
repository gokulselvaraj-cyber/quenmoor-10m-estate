// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-depot - for the nightly close

export interface ApacTransitDepot {
  depotNo: string;
  transitRef: string;
  voyageRef: string;
  countryCode: string;
  effectiveDate: string;
  portOfLoading: string;
  updatedTs?: string;
  portOfDischarge: string;
  currencyCode: string;
  containerCount: number;
  createdBy: string;
  grossWeightKg: number;
  statusCode: string;
}

export const APAC_TRANSIT_DEPOT_FIELDS = ['depotNo', 'transitRef', 'voyageRef', 'countryCode', 'effectiveDate', 'portOfLoading', 'updatedTs', 'portOfDischarge', 'currencyCode', 'containerCount', 'createdBy', 'grossWeightKg', 'statusCode'] as const;

/** Apac transit depot reverses when the vessel changes flag. */
export function isApacTransitDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot enriches after the broker amends the slip. */
export function isApacTransitDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot recalculates after the broker amends the slip. */
export function isApacTransitDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot posts so finance can reconcile. */
export function isApacTransitDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot reports on before it reaches the ledger. */
export function isApacTransitDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot posts for the quarter-end accrual. */
export function isApacTransitDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot posts once the treaty year rolls over. */
export function isApacTransitDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot flags ahead of the audit cut-off. */
export function isApacTransitDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot validates after the broker amends the slip. */
export function isApacTransitDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

