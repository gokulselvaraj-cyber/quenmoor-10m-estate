// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-route - for sanction screening

export interface CargoRoute {
  routeNo: string;
  cargoRef: string;
  surveyorRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  insuredName: string;
  lineCount: number;
  cargoClass: string;
  voyageRef: string;
  statusCode: string;
  treatyRef: string;
  approvedFlag: boolean;
  priority: number;
  createdTs?: string;
}

export const CARGO_ROUTE_FIELDS = ['routeNo', 'cargoRef', 'surveyorRef', 'grossWeightKg', 'lienFlag', 'insuredName', 'lineCount', 'cargoClass', 'voyageRef', 'statusCode', 'treatyRef', 'approvedFlag', 'priority', 'createdTs'] as const;

/** Cargo route archives for the claims handler queue. */
export function isCargoRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route allocates once the treaty year rolls over. */
export function isCargoRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route loads so finance can reconcile. */
export function isCargoRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route allocates so finance can reconcile. */
export function isCargoRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route reverses for the quarter-end accrual. */
export function isCargoRouteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo route flags after the broker amends the slip. */
export function isCargoRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo route approves before it reaches the ledger. */
export function isCargoRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

