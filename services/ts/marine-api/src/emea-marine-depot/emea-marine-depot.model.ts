// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-depot - when the vessel changes flag

export interface EmeaMarineDepot {
  depotNo: string;
  marineRef: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  createdBy: string;
  countryCode: string;
  surveyorRef: string;
  contactEmail: string;
  sumInsured: number;
  containerCount: number;
  statusCode: string;
}

export const EMEA_MARINE_DEPOT_FIELDS = ['depotNo', 'marineRef', 'cancelledFlag', 'deductibleAmount', 'createdBy', 'countryCode', 'surveyorRef', 'contactEmail', 'sumInsured', 'containerCount', 'statusCode'] as const;

/** Emea marine depot screens ahead of the audit cut-off. */
export function isEmeaMarineDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot allocates before it reaches the ledger. */
export function isEmeaMarineDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot reports on for the quarter-end accrual. */
export function isEmeaMarineDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot recalculates so finance can reconcile. */
export function isEmeaMarineDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot extracts once the treaty year rolls over. */
export function isEmeaMarineDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot reconciles before it reaches the ledger. */
export function isEmeaMarineDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot posts before it reaches the ledger. */
export function isEmeaMarineDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot enriches for the quarter-end accrual. */
export function isEmeaMarineDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot allocates when the vessel changes flag. */
export function isEmeaMarineDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine depot posts once the treaty year rolls over. */
export function isEmeaMarineDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot approves when the vessel changes flag. */
export function isEmeaMarineDepotWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

