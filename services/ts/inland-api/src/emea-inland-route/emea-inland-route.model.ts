// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-route - for the quarter-end accrual

export interface EmeaInlandRoute {
  routeNo: string;
  inlandRef: string;
  priority: number;
  approvedFlag: boolean;
  contactEmail: string;
  effectiveDate: string;
  insuredName: string;
  statusCode: string;
  vesselName: string;
  brokerRef: string;
  reserveAmount: number;
  sumInsured: number;
  lienFlag: boolean;
}

export const EMEA_INLAND_ROUTE_FIELDS = ['routeNo', 'inlandRef', 'priority', 'approvedFlag', 'contactEmail', 'effectiveDate', 'insuredName', 'statusCode', 'vesselName', 'brokerRef', 'reserveAmount', 'sumInsured', 'lienFlag'] as const;

/** Emea inland route screens after the broker amends the slip. */
export function isEmeaInlandRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route enriches for the nightly close. */
export function isEmeaInlandRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route reconciles for the claims handler queue. */
export function isEmeaInlandRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route archives for the monthly bordereau. */
export function isEmeaInlandRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route extracts when the surveyor report arrives. */
export function isEmeaInlandRouteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route reports on for sanction screening. */
export function isEmeaInlandRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route screens after the broker amends the slip. */
export function isEmeaInlandRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route archives for the claims handler queue. */
export function isEmeaInlandRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route flags when the surveyor report arrives. */
export function isEmeaInlandRouteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route loads when the vessel changes flag. */
export function isEmeaInlandRouteWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route posts after the broker amends the slip. */
export function isEmeaInlandRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route approves once the treaty year rolls over. */
export function isEmeaInlandRouteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route re-rates ahead of the audit cut-off. */
export function isEmeaInlandRouteWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

