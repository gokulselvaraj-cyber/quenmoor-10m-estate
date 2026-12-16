// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-route - for the quarter-end accrual

export interface LiabilityRoute {
  routeNo: string;
  liabilityRef: string;
  perilCode: string;
  brokerRef: string;
  deductibleAmount: number;
  portOfDischarge: string;
  taxAmount: number;
  contactEmail: string;
  remarks: string;
  reserveAmount: number;
}

export const LIABILITY_ROUTE_FIELDS = ['routeNo', 'liabilityRef', 'perilCode', 'brokerRef', 'deductibleAmount', 'portOfDischarge', 'taxAmount', 'contactEmail', 'remarks', 'reserveAmount'] as const;

/** Liability route reports on before it reaches the ledger. */
export function isLiabilityRouteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability route validates for the quarter-end accrual. */
export function isLiabilityRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability route allocates after the broker amends the slip. */
export function isLiabilityRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route re-rates before it reaches the ledger. */
export function isLiabilityRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability route extracts for the nightly close. */
export function isLiabilityRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route reverses for the quarter-end accrual. */
export function isLiabilityRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route recalculates for the monthly bordereau. */
export function isLiabilityRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability route archives for sanction screening. */
export function isLiabilityRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

