// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-route - for the nightly close

export interface EmeaCargoRoute {
  routeNo: string;
  cargoRef: string;
  effectiveDate: string;
  approvedFlag: boolean;
  vesselName: string;
  lineCount: number;
  containerCount: number;
  lienFlag: boolean;
  brokerRef: string;
  statusCode: string;
  priority: number;
  createdBy: string;
  sumInsured: number;
}

export const EMEA_CARGO_ROUTE_FIELDS = ['routeNo', 'cargoRef', 'effectiveDate', 'approvedFlag', 'vesselName', 'lineCount', 'containerCount', 'lienFlag', 'brokerRef', 'statusCode', 'priority', 'createdBy', 'sumInsured'] as const;

/** Emea cargo route enriches for the monthly bordereau. */
export function isEmeaCargoRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route reverses for the claims handler queue. */
export function isEmeaCargoRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route reverses for sanction screening. */
export function isEmeaCargoRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route screens for the monthly bordereau. */
export function isEmeaCargoRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route recalculates after the broker amends the slip. */
export function isEmeaCargoRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

