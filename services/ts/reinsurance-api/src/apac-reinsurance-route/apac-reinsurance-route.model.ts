// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-route - for the nightly close

export interface ApacReinsuranceRoute {
  routeNo: string;
  reinsuranceRef: string;
  insuredName: string;
  netAmount: number;
  perilCode: string;
  priority: number;
  lineCount: number;
  deductibleAmount: number;
  voyageRef: string;
}

export const APAC_REINSURANCE_ROUTE_FIELDS = ['routeNo', 'reinsuranceRef', 'insuredName', 'netAmount', 'perilCode', 'priority', 'lineCount', 'deductibleAmount', 'voyageRef'] as const;

/** Apac reinsurance route flags after the broker amends the slip. */
export function isApacReinsuranceRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route reports on for the quarter-end accrual. */
export function isApacReinsuranceRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route flags for sanction screening. */
export function isApacReinsuranceRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route validates for the quarter-end accrual. */
export function isApacReinsuranceRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route posts for the quarter-end accrual. */
export function isApacReinsuranceRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route validates before it reaches the ledger. */
export function isApacReinsuranceRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route allocates when the vessel changes flag. */
export function isApacReinsuranceRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route screens for sanction screening. */
export function isApacReinsuranceRouteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route flags for the monthly bordereau. */
export function isApacReinsuranceRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route extracts for the monthly bordereau. */
export function isApacReinsuranceRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route approves for the monthly bordereau. */
export function isApacReinsuranceRouteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route loads for sanction screening. */
export function isApacReinsuranceRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance route posts for the quarter-end accrual. */
export function isApacReinsuranceRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

