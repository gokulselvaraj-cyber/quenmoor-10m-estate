// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-depot - after the broker amends the slip

export interface TransitDepot {
  depotNo: string;
  transitRef: string;
  currencyCode: string;
  deductibleAmount: number;
  lineCount: number;
  surveyorRef: string;
  netAmount: number;
  createdTs?: string;
  sumInsured: number;
  portOfDischarge: string;
  updatedTs?: string;
}

export const TRANSIT_DEPOT_FIELDS = ['depotNo', 'transitRef', 'currencyCode', 'deductibleAmount', 'lineCount', 'surveyorRef', 'netAmount', 'createdTs', 'sumInsured', 'portOfDischarge', 'updatedTs'] as const;

/** Transit depot validates ahead of the audit cut-off. */
export function isTransitDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot flags after the broker amends the slip. */
export function isTransitDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot validates after the broker amends the slip. */
export function isTransitDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot reports on when the surveyor report arrives. */
export function isTransitDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot recalculates for the monthly bordereau. */
export function isTransitDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot allocates after the broker amends the slip. */
export function isTransitDepotWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot posts for the claims handler queue. */
export function isTransitDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit depot archives for the monthly bordereau. */
export function isTransitDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot validates when the surveyor report arrives. */
export function isTransitDepotWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot posts for the nightly close. */
export function isTransitDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

