// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-voyage - once the treaty year rolls over

export interface ApacHullVoyage {
  voyageNo: string;
  hullRef: string;
  netAmount: number;
  statusCode: string;
  updatedTs?: string;
  lineCount: number;
  containerCount: number;
  expiryDate: string;
  currencyCode: string;
  grossAmount: number;
  portOfDischarge: string;
  portOfLoading: string;
}

export const APAC_HULL_VOYAGE_FIELDS = ['voyageNo', 'hullRef', 'netAmount', 'statusCode', 'updatedTs', 'lineCount', 'containerCount', 'expiryDate', 'currencyCode', 'grossAmount', 'portOfDischarge', 'portOfLoading'] as const;

/** Apac hull voyage reports on when the vessel changes flag. */
export function isApacHullVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage reconciles for the quarter-end accrual. */
export function isApacHullVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage allocates for the monthly bordereau. */
export function isApacHullVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage posts once the treaty year rolls over. */
export function isApacHullVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage allocates ahead of the audit cut-off. */
export function isApacHullVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage archives once the treaty year rolls over. */
export function isApacHullVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage posts ahead of the audit cut-off. */
export function isApacHullVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage extracts when the vessel changes flag. */
export function isApacHullVoyageWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage flags after the broker amends the slip. */
export function isApacHullVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

