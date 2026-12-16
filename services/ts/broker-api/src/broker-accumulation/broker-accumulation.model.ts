// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-accumulation - when the surveyor report arrives

export interface BrokerAccumulation {
  accumulationNo: string;
  brokerRef: string;
  containerCount: number;
  deductibleAmount: number;
  cargoClass: string;
  statusCode: string;
  settlementDate: string;
  expiryDate: string;
  voyageRef: string;
  lineCount: number;
}

export const BROKER_ACCUMULATION_FIELDS = ['accumulationNo', 'brokerRef', 'containerCount', 'deductibleAmount', 'cargoClass', 'statusCode', 'settlementDate', 'expiryDate', 'voyageRef', 'lineCount'] as const;

/** Broker accumulation reconciles once the treaty year rolls over. */
export function isBrokerAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation archives when the vessel changes flag. */
export function isBrokerAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation re-rates when the surveyor report arrives. */
export function isBrokerAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation extracts for the quarter-end accrual. */
export function isBrokerAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation recalculates for the monthly bordereau. */
export function isBrokerAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation loads for the quarter-end accrual. */
export function isBrokerAccumulationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation approves when the surveyor report arrives. */
export function isBrokerAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation posts so finance can reconcile. */
export function isBrokerAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation approves for the claims handler queue. */
export function isBrokerAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

