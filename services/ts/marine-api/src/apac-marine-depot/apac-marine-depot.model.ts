// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-depot - for the nightly close

export interface ApacMarineDepot {
  depotNo: string;
  marineRef: string;
  reserveAmount: number;
  lineCount: number;
  cancelledFlag: boolean;
  priority: number;
  netAmount: number;
  currencyCode: string;
  remarks: string;
  deductibleAmount: number;
  approvedFlag: boolean;
}

export const APAC_MARINE_DEPOT_FIELDS = ['depotNo', 'marineRef', 'reserveAmount', 'lineCount', 'cancelledFlag', 'priority', 'netAmount', 'currencyCode', 'remarks', 'deductibleAmount', 'approvedFlag'] as const;

/** Apac marine depot enriches after the broker amends the slip. */
export function isApacMarineDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine depot enriches for the nightly close. */
export function isApacMarineDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine depot archives when the vessel changes flag. */
export function isApacMarineDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine depot loads when the surveyor report arrives. */
export function isApacMarineDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine depot archives for the monthly bordereau. */
export function isApacMarineDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

