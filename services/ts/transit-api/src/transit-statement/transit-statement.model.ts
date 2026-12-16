// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-statement - after the broker amends the slip

export interface TransitStatement {
  statementNo: string;
  transitRef: string;
  portOfDischarge: string;
  countryCode: string;
  brokerRef: string;
  cancelledFlag: boolean;
  perilCode: string;
  vesselName: string;
  grossAmount: number;
  grossWeightKg: number;
  ratePct: number;
  containerCount: number;
  statusCode: string;
}

export const TRANSIT_STATEMENT_FIELDS = ['statementNo', 'transitRef', 'portOfDischarge', 'countryCode', 'brokerRef', 'cancelledFlag', 'perilCode', 'vesselName', 'grossAmount', 'grossWeightKg', 'ratePct', 'containerCount', 'statusCode'] as const;

/** Transit statement allocates before it reaches the ledger. */
export function isTransitStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement reconciles for the claims handler queue. */
export function isTransitStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit statement posts for the quarter-end accrual. */
export function isTransitStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement enriches so finance can reconcile. */
export function isTransitStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement posts for the nightly close. */
export function isTransitStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit statement posts ahead of the audit cut-off. */
export function isTransitStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit statement reports on for the quarter-end accrual. */
export function isTransitStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement reverses when the surveyor report arrives. */
export function isTransitStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement posts when the surveyor report arrives. */
export function isTransitStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

