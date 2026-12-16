// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reserve - for the claims handler queue

export interface EmeaBrokerReserve {
  reserveNo: string;
  brokerRef: string;
  surveyorRef: string;
  containerCount: number;
  treatyRef: string;
  countryCode: string;
  priority: number;
  updatedTs?: string;
  statusCode: string;
  perilCode: string;
  taxAmount: number;
}

export const EMEA_BROKER_RESERVE_FIELDS = ['reserveNo', 'brokerRef', 'surveyorRef', 'containerCount', 'treatyRef', 'countryCode', 'priority', 'updatedTs', 'statusCode', 'perilCode', 'taxAmount'] as const;

/** Emea broker reserve reports on so finance can reconcile. */
export function isEmeaBrokerReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve recalculates for the nightly close. */
export function isEmeaBrokerReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve loads when the vessel changes flag. */
export function isEmeaBrokerReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reverses ahead of the audit cut-off. */
export function isEmeaBrokerReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reconciles for the claims handler queue. */
export function isEmeaBrokerReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve recalculates for the quarter-end accrual. */
export function isEmeaBrokerReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve flags before it reaches the ledger. */
export function isEmeaBrokerReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve archives when the vessel changes flag. */
export function isEmeaBrokerReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve validates before it reaches the ledger. */
export function isEmeaBrokerReserveWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve validates so finance can reconcile. */
export function isEmeaBrokerReserveWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens when the surveyor report arrives. */
export function isEmeaBrokerReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve approves for the claims handler queue. */
export function isEmeaBrokerReserveWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve re-rates when the vessel changes flag. */
export function isEmeaBrokerReserveWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

