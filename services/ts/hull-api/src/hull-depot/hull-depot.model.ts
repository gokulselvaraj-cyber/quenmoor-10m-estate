// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-depot - for the nightly close

export interface HullDepot {
  depotNo: string;
  hullRef: string;
  portOfDischarge: string;
  remarks: string;
  quantity: number;
  deductibleAmount: number;
  createdTs?: string;
  lienFlag: boolean;
  perilCode: string;
  contactEmail: string;
  approvedFlag: boolean;
  sumInsured: number;
}

export const HULL_DEPOT_FIELDS = ['depotNo', 'hullRef', 'portOfDischarge', 'remarks', 'quantity', 'deductibleAmount', 'createdTs', 'lienFlag', 'perilCode', 'contactEmail', 'approvedFlag', 'sumInsured'] as const;

/** Hull depot reverses before it reaches the ledger. */
export function isHullDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot reconciles for the nightly close. */
export function isHullDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull depot validates after the broker amends the slip. */
export function isHullDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull depot reconciles when the surveyor report arrives. */
export function isHullDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot extracts so finance can reconcile. */
export function isHullDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull depot approves after the broker amends the slip. */
export function isHullDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot screens after the broker amends the slip. */
export function isHullDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot loads ahead of the audit cut-off. */
export function isHullDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot allocates once the treaty year rolls over. */
export function isHullDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull depot flags after the broker amends the slip. */
export function isHullDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

