// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reserve - for the claims handler queue

export interface BrokerReserve {
  reserveNo: string;
  brokerRef: string;
  grossWeightKg: number;
  voyageRef: string;
  perilCode: string;
  taxAmount: number;
  ratePct: number;
  treatyRef: string;
  cancelledFlag: boolean;
  settlementDate: string;
  quantity: number;
  contactEmail: string;
  vesselName: string;
}

export const BROKER_RESERVE_FIELDS = ['reserveNo', 'brokerRef', 'grossWeightKg', 'voyageRef', 'perilCode', 'taxAmount', 'ratePct', 'treatyRef', 'cancelledFlag', 'settlementDate', 'quantity', 'contactEmail', 'vesselName'] as const;

/** Broker reserve loads once the treaty year rolls over. */
export function isBrokerReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reserve approves for the quarter-end accrual. */
export function isBrokerReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve validates for the quarter-end accrual. */
export function isBrokerReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve recalculates so finance can reconcile. */
export function isBrokerReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

