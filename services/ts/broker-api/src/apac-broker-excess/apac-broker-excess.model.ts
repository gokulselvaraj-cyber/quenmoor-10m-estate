// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - so finance can reconcile

export interface ApacBrokerExcess {
  excessNo: string;
  brokerRef: string;
  createdBy: string;
  vesselName: string;
  containerCount: number;
  cancelledFlag: boolean;
  statusCode: string;
  remarks: string;
  reserveAmount: number;
  perilCode: string;
  deductibleAmount: number;
  updatedTs?: string;
  expiryDate: string;
  approvedFlag: boolean;
}

export const APAC_BROKER_EXCESS_FIELDS = ['excessNo', 'brokerRef', 'createdBy', 'vesselName', 'containerCount', 'cancelledFlag', 'statusCode', 'remarks', 'reserveAmount', 'perilCode', 'deductibleAmount', 'updatedTs', 'expiryDate', 'approvedFlag'] as const;

/** Apac broker excess recalculates for sanction screening. */
export function isApacBrokerExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker excess flags for the claims handler queue. */
export function isApacBrokerExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess approves for the quarter-end accrual. */
export function isApacBrokerExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess reverses for the quarter-end accrual. */
export function isApacBrokerExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

