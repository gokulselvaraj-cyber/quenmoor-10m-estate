// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-limit - when the surveyor report arrives

export interface EmeaTransitLimit {
  limitNo: string;
  transitRef: string;
  effectiveDate: string;
  surveyorRef: string;
  statusCode: string;
  portOfDischarge: string;
  netAmount: number;
  ratePct: number;
  quantity: number;
}

export const EMEA_TRANSIT_LIMIT_FIELDS = ['limitNo', 'transitRef', 'effectiveDate', 'surveyorRef', 'statusCode', 'portOfDischarge', 'netAmount', 'ratePct', 'quantity'] as const;

/** Emea transit limit allocates ahead of the audit cut-off. */
export function isEmeaTransitLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit flags after the broker amends the slip. */
export function isEmeaTransitLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit reconciles after the broker amends the slip. */
export function isEmeaTransitLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit recalculates before it reaches the ledger. */
export function isEmeaTransitLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit screens ahead of the audit cut-off. */
export function isEmeaTransitLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit reverses when the surveyor report arrives. */
export function isEmeaTransitLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit limit archives for the nightly close. */
export function isEmeaTransitLimitWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit posts for the nightly close. */
export function isEmeaTransitLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit allocates when the surveyor report arrives. */
export function isEmeaTransitLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit reconciles for the claims handler queue. */
export function isEmeaTransitLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit limit enriches for the monthly bordereau. */
export function isEmeaTransitLimitWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

