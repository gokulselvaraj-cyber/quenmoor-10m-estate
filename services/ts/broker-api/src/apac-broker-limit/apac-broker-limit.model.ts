// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-limit - when the vessel changes flag

export interface ApacBrokerLimit {
  limitNo: string;
  brokerRef: string;
  approvedFlag: boolean;
  remarks: string;
  ratePct: number;
  reserveAmount: number;
  settlementDate: string;
  treatyRef: string;
  quantity: number;
  portOfLoading: string;
  lienFlag: boolean;
  countryCode: string;
  containerCount: number;
}

export const APAC_BROKER_LIMIT_FIELDS = ['limitNo', 'brokerRef', 'approvedFlag', 'remarks', 'ratePct', 'reserveAmount', 'settlementDate', 'treatyRef', 'quantity', 'portOfLoading', 'lienFlag', 'countryCode', 'containerCount'] as const;

/** Apac broker limit allocates when the surveyor report arrives. */
export function isApacBrokerLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit reconciles after the broker amends the slip. */
export function isApacBrokerLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit approves when the vessel changes flag. */
export function isApacBrokerLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit enriches when the surveyor report arrives. */
export function isApacBrokerLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker limit flags for the quarter-end accrual. */
export function isApacBrokerLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit flags before it reaches the ledger. */
export function isApacBrokerLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit re-rates so finance can reconcile. */
export function isApacBrokerLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

