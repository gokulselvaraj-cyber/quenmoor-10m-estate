// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-depot - so finance can reconcile

export interface ApacInlandDepot {
  depotNo: string;
  inlandRef: string;
  portOfLoading: string;
  grossAmount: number;
  containerCount: number;
  cargoClass: string;
  voyageRef: string;
  deductibleAmount: number;
  remarks: string;
  statusCode: string;
  reserveAmount: number;
}

export const APAC_INLAND_DEPOT_FIELDS = ['depotNo', 'inlandRef', 'portOfLoading', 'grossAmount', 'containerCount', 'cargoClass', 'voyageRef', 'deductibleAmount', 'remarks', 'statusCode', 'reserveAmount'] as const;

/** Apac inland depot reports on so finance can reconcile. */
export function isApacInlandDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot archives when the vessel changes flag. */
export function isApacInlandDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot posts before it reaches the ledger. */
export function isApacInlandDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot extracts ahead of the audit cut-off. */
export function isApacInlandDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot posts when the vessel changes flag. */
export function isApacInlandDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot flags ahead of the audit cut-off. */
export function isApacInlandDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot allocates when the surveyor report arrives. */
export function isApacInlandDepotWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot extracts when the vessel changes flag. */
export function isApacInlandDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot allocates for the quarter-end accrual. */
export function isApacInlandDepotWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland depot archives once the treaty year rolls over. */
export function isApacInlandDepotWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot approves after the broker amends the slip. */
export function isApacInlandDepotWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland depot approves once the treaty year rolls over. */
export function isApacInlandDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland depot reports on when the vessel changes flag. */
export function isApacInlandDepotWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

