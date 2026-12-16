// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-clause - ahead of the audit cut-off

export interface BrokerClause {
  clauseNo: string;
  brokerRef: string;
  priority: number;
  insuredName: string;
  quantity: number;
  statusCode: string;
  voyageRef: string;
  countryCode: string;
  lineCount: number;
  treatyRef: string;
  cargoClass: string;
  taxAmount: number;
}

export const BROKER_CLAUSE_FIELDS = ['clauseNo', 'brokerRef', 'priority', 'insuredName', 'quantity', 'statusCode', 'voyageRef', 'countryCode', 'lineCount', 'treatyRef', 'cargoClass', 'taxAmount'] as const;

/** Broker clause enriches for the claims handler queue. */
export function isBrokerClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker clause recalculates for the nightly close. */
export function isBrokerClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker clause screens for the monthly bordereau. */
export function isBrokerClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker clause reverses when the vessel changes flag. */
export function isBrokerClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

