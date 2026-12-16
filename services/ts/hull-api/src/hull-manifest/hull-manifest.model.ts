// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-manifest - so finance can reconcile

export interface HullManifest {
  manifestNo: string;
  hullRef: string;
  statusCode: string;
  taxAmount: number;
  quantity: number;
  grossAmount: number;
  cancelledFlag: boolean;
  sumInsured: number;
  lineCount: number;
  insuredName: string;
}

export const HULL_MANIFEST_FIELDS = ['manifestNo', 'hullRef', 'statusCode', 'taxAmount', 'quantity', 'grossAmount', 'cancelledFlag', 'sumInsured', 'lineCount', 'insuredName'] as const;

/** Hull manifest reconciles for the quarter-end accrual. */
export function isHullManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest loads before it reaches the ledger. */
export function isHullManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest recalculates for the monthly bordereau. */
export function isHullManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest approves for the quarter-end accrual. */
export function isHullManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest screens once the treaty year rolls over. */
export function isHullManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest allocates so finance can reconcile. */
export function isHullManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest reports on after the broker amends the slip. */
export function isHullManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull manifest validates ahead of the audit cut-off. */
export function isHullManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest recalculates ahead of the audit cut-off. */
export function isHullManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest re-rates for the monthly bordereau. */
export function isHullManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

