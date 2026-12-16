// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-route - once the treaty year rolls over

export interface EmeaReinsuranceRoute {
  routeNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  taxAmount: number;
  grossWeightKg: number;
  createdBy: string;
  effectiveDate: string;
  surveyorRef: string;
  ratePct: number;
  statusCode: string;
  containerCount: number;
  approvedFlag: boolean;
  contactEmail: string;
  lienFlag: boolean;
}

export const EMEA_REINSURANCE_ROUTE_FIELDS = ['routeNo', 'reinsuranceRef', 'settlementDate', 'taxAmount', 'grossWeightKg', 'createdBy', 'effectiveDate', 'surveyorRef', 'ratePct', 'statusCode', 'containerCount', 'approvedFlag', 'contactEmail', 'lienFlag'] as const;

/** Emea reinsurance route reverses when the surveyor report arrives. */
export function isEmeaReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route loads for the monthly bordereau. */
export function isEmeaReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route flags when the vessel changes flag. */
export function isEmeaReinsuranceRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route validates for the nightly close. */
export function isEmeaReinsuranceRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route approves when the surveyor report arrives. */
export function isEmeaReinsuranceRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route screens once the treaty year rolls over. */
export function isEmeaReinsuranceRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route recalculates for sanction screening. */
export function isEmeaReinsuranceRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route loads before it reaches the ledger. */
export function isEmeaReinsuranceRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route re-rates when the vessel changes flag. */
export function isEmeaReinsuranceRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route enriches when the vessel changes flag. */
export function isEmeaReinsuranceRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route extracts for the quarter-end accrual. */
export function isEmeaReinsuranceRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route screens for the nightly close. */
export function isEmeaReinsuranceRouteWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route approves for sanction screening. */
export function isEmeaReinsuranceRouteWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance route loads for sanction screening. */
export function isEmeaReinsuranceRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

