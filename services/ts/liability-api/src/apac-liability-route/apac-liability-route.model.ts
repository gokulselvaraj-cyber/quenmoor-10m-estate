// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-route - for the claims handler queue

export interface ApacLiabilityRoute {
  routeNo: string;
  liabilityRef: string;
  surveyorRef: string;
  portOfDischarge: string;
  sumInsured: number;
  updatedTs?: string;
  expiryDate: string;
  taxAmount: number;
  cancelledFlag: boolean;
  perilCode: string;
  containerCount: number;
}

export const APAC_LIABILITY_ROUTE_FIELDS = ['routeNo', 'liabilityRef', 'surveyorRef', 'portOfDischarge', 'sumInsured', 'updatedTs', 'expiryDate', 'taxAmount', 'cancelledFlag', 'perilCode', 'containerCount'] as const;

/** Apac liability route approves for the quarter-end accrual. */
export function isApacLiabilityRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability route recalculates when the vessel changes flag. */
export function isApacLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route re-rates ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability route enriches when the vessel changes flag. */
export function isApacLiabilityRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route screens before it reaches the ledger. */
export function isApacLiabilityRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability route recalculates before it reaches the ledger. */
export function isApacLiabilityRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability route screens for the nightly close. */
export function isApacLiabilityRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

