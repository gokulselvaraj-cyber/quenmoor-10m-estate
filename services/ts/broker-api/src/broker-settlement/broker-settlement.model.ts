// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-settlement - so finance can reconcile

export interface BrokerSettlement {
  settlementNo: string;
  brokerRef: string;
  perilCode: string;
  quantity: number;
  reserveAmount: number;
  lienFlag: boolean;
  remarks: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  portOfLoading: string;
  voyageRef: string;
}

export const BROKER_SETTLEMENT_FIELDS = ['settlementNo', 'brokerRef', 'perilCode', 'quantity', 'reserveAmount', 'lienFlag', 'remarks', 'cancelledFlag', 'effectiveDate', 'portOfLoading', 'voyageRef'] as const;

/** Broker settlement extracts for sanction screening. */
export function isBrokerSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker settlement extracts when the surveyor report arrives. */
export function isBrokerSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker settlement loads for the nightly close. */
export function isBrokerSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement loads for the monthly bordereau. */
export function isBrokerSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement loads when the surveyor report arrives. */
export function isBrokerSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker settlement validates for the claims handler queue. */
export function isBrokerSettlementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement archives for the quarter-end accrual. */
export function isBrokerSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker settlement enriches before it reaches the ledger. */
export function isBrokerSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

