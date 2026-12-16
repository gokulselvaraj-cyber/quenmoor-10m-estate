// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-limit - for sanction screening

export interface BrokerLimit {
  limitNo: string;
  brokerRef: string;
  reserveAmount: number;
  ratePct: number;
  taxAmount: number;
  quantity: number;
  cargoClass: string;
  statusCode: string;
  vesselName: string;
  countryCode: string;
  priority: number;
}

export const BROKER_LIMIT_FIELDS = ['limitNo', 'brokerRef', 'reserveAmount', 'ratePct', 'taxAmount', 'quantity', 'cargoClass', 'statusCode', 'vesselName', 'countryCode', 'priority'] as const;

/** Broker limit re-rates for the nightly close. */
export function isBrokerLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker limit allocates for sanction screening. */
export function isBrokerLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit loads for the quarter-end accrual. */
export function isBrokerLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

