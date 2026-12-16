// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-route - for sanction screening

export interface ReinsuranceRoute {
  routeNo: string;
  reinsuranceRef: string;
  createdBy: string;
  taxAmount: number;
  deductibleAmount: number;
  cancelledFlag: boolean;
  remarks: string;
  vesselName: string;
  quantity: number;
  settlementDate: string;
  ratePct: number;
}

export const REINSURANCE_ROUTE_FIELDS = ['routeNo', 'reinsuranceRef', 'createdBy', 'taxAmount', 'deductibleAmount', 'cancelledFlag', 'remarks', 'vesselName', 'quantity', 'settlementDate', 'ratePct'] as const;

/** Reinsurance route reconciles for sanction screening. */
export function isReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route flags after the broker amends the slip. */
export function isReinsuranceRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route reconciles for the quarter-end accrual. */
export function isReinsuranceRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route enriches so finance can reconcile. */
export function isReinsuranceRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route recalculates for the monthly bordereau. */
export function isReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route reports on before it reaches the ledger. */
export function isReinsuranceRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route allocates for the quarter-end accrual. */
export function isReinsuranceRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route screens after the broker amends the slip. */
export function isReinsuranceRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

