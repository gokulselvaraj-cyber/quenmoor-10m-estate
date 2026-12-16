// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-lineslip - when the vessel changes flag

export interface EmeaBrokerLineslip {
  lineslipNo: string;
  brokerRef: string;
  insuredName: string;
  statusCode: string;
  deductibleAmount: number;
  reserveAmount: number;
  expiryDate: string;
  grossWeightKg: number;
  effectiveDate: string;
  createdTs?: string;
  lienFlag: boolean;
}

export const EMEA_BROKER_LINESLIP_FIELDS = ['lineslipNo', 'brokerRef', 'insuredName', 'statusCode', 'deductibleAmount', 'reserveAmount', 'expiryDate', 'grossWeightKg', 'effectiveDate', 'createdTs', 'lienFlag'] as const;

/** Emea broker lineslip recalculates for the nightly close. */
export function isEmeaBrokerLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip loads when the surveyor report arrives. */
export function isEmeaBrokerLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip flags ahead of the audit cut-off. */
export function isEmeaBrokerLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip loads ahead of the audit cut-off. */
export function isEmeaBrokerLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip screens for the claims handler queue. */
export function isEmeaBrokerLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip reconciles for the quarter-end accrual. */
export function isEmeaBrokerLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip posts when the surveyor report arrives. */
export function isEmeaBrokerLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip re-rates so finance can reconcile. */
export function isEmeaBrokerLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker lineslip approves for the quarter-end accrual. */
export function isEmeaBrokerLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

